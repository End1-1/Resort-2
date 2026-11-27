#include "dlggiftcartstatus.h"
#include "ui_dlggiftcartstatus.h"
#include "giftcartstore.h"
#include "basewidget.h"
#include "cacherights.h"
#include "message.h"

DlgGiftCartStatus::DlgGiftCartStatus(int cardId, const QString &cardCode, QWidget *parent) :
    BaseExtendedDialog(parent),
    ui(new Ui::DlgGiftCartStatus),
    fCardId(cardId),
    fCardCode(cardCode.trimmed()),
    fCurrentStatus(0),
    fSold(false)
{
    ui->setupUi(this);

    if(!loadCard()) {
        reject();
        return;
    }

    populateStatuses();
}

DlgGiftCartStatus::~DlgGiftCartStatus()
{
    delete ui;
}

bool DlgGiftCartStatus::loadCard()
{
    if(!fMainWindow->fDb.fDb.isOpen()) {
        message_error(tr("Database is not connected."));
        return false;
    }

    Database &db = fMainWindow->fDb;
    QMap<QString, QVariant> bind;
    QList<QList<QVariant> > rows;

    const QString selectBody = QStringLiteral(
        "select c.f_id, c.f_code, c.f_initialamount, coalesce(c.f_status, 0) as f_status, "
        "coalesce(s.f_name, '') as f_status_name, coalesce(c.f_fiscal, 0) as f_fiscal, "
        "coalesce(c.f_info, '') as f_info "
        "from d_gift_cart c "
        "left join d_gift_cart_statuses s on s.f_id=c.f_status ");

    auto runSelect = [&](const QString &whereSql, QMap<QString, QVariant> b) -> int {
        rows.clear();
        return db.select(selectBody + whereSql, b, rows);
    };

    // Prefer unique f_code: row id can be wrong if grid columns shifted.
    int selectResult = -2;
    if(!fCardCode.isEmpty()) {
        bind.clear();
        bind[":f_code"] = fCardCode;
        selectResult = runSelect(QStringLiteral("where c.f_code=:f_code"), bind);
    }
    if(rows.isEmpty() && fCardId > 0) {
        bind.clear();
        bind[":f_id"] = fCardId;
        selectResult = runSelect(QStringLiteral("where c.f_id=:f_id"), bind);
    }

    if(selectResult == -1) {
        message_error(db.fLastError.isEmpty() ? tr("Gift card not found.") : db.fLastError);
        return false;
    }

    if(rows.isEmpty()) {
        message_error(tr("Gift card not found."));
        return false;
    }

    fCardId = rows.at(0).at(0).toInt();
    fCardCode = rows.at(0).at(1).toString().trimmed();
    ui->leCode->setText(fCardCode);
    ui->leAmount->setText(QString::number(rows.at(0).at(2).toDouble(), 'f', 0));
    fCurrentStatus = rows.at(0).at(3).toInt();
    // Sold = real fiscal receipt number (>0). Negative placeholders (-1/-88) are not sold.
    fSold = rows.at(0).at(5).toInt() > 0;
    fOriginalInfo = rows.at(0).at(6).toString();
    ui->leInfo->setText(fOriginalInfo);

    QString currentName = rows.at(0).at(4).toString();
    if(currentName.isEmpty() && GiftCartStore::isSoldStatus(fCurrentStatus)) {
        currentName = tr("Sold");
    } else if(currentName.isEmpty() && fCurrentStatus > 0) {
        currentName = QString::number(fCurrentStatus);
    }
    ui->leCurrentStatus->setText(currentName);

    return true;
}

void DlgGiftCartStatus::populateStatuses()
{
    ui->cbNewStatus->clear();

    if(!fMainWindow->fDb.fDb.isOpen()) {
        message_error(tr("Database is not connected."));
        ui->btnOk->setEnabled(false);
        return;
    }

    Database &db = fMainWindow->fDb;
    QMap<QString, QVariant> bind;
    QList<QList<QVariant> > rows;
    if(db.select("select f_id, f_name from d_gift_cart_statuses order by f_id", bind, rows) < 0) {
        message_error(db.fLastError);
        ui->btnOk->setEnabled(false);
        return;
    }

    int currentIndex = -1;
    auto addStatusItem = [&](int statusId, const QString &name) {
        QString label = name;
        if(label.isEmpty()) {
            label = QString::number(statusId);
        }
        if(statusId == fCurrentStatus) {
            label += tr(" (current)");
        }
        const int idx = ui->cbNewStatus->count();
        ui->cbNewStatus->addItem(label, statusId);
        if(statusId == fCurrentStatus) {
            currentIndex = idx;
        }
    };

    if(fSold) {
        if(!GiftCartStore::isSoldStatus(fCurrentStatus)) {
            for(const QList<QVariant> &row : rows) {
                if(row.at(0).toInt() == GiftCartStore::SOLD_CARD_STATUS) {
                    addStatusItem(row.at(0).toInt(), row.at(1).toString());
                    break;
                }
            }
        } else {
            for(const QList<QVariant> &row : rows) {
                if(row.at(0).toInt() == fCurrentStatus) {
                    addStatusItem(row.at(0).toInt(), row.at(1).toString());
                    break;
                }
            }
        }
    } else {
        for(const QList<QVariant> &row : rows) {
            addStatusItem(row.at(0).toInt(), row.at(1).toString());
        }
    }

    if(currentIndex >= 0) {
        ui->cbNewStatus->setCurrentIndex(currentIndex);
    } else if(ui->cbNewStatus->count() > 0) {
        ui->cbNewStatus->setCurrentIndex(0);
    }

    // Comment can always be saved after a successful load.
    ui->btnOk->setEnabled(true);
}

bool DlgGiftCartStatus::saveInfo(const QString &info, QString &error)
{
    Database &db = fMainWindow->fDb;
    QMap<QString, QVariant> bind;
    bind[":f_info"] = info;
    if(!db.update("d_gift_cart", bind, where_id(fCardId))) {
        error = db.fLastError;
        return false;
    }
    return true;
}

void DlgGiftCartStatus::on_btnOk_clicked()
{
    if(!check_permission(pr_gift_cart_change_status)) {
        message_error(tr("Access denied"));
        return;
    }

    const QString newInfo = ui->leInfo->text().trimmed();
    const bool infoChanged = newInfo != fOriginalInfo.trimmed();

    bool statusChanged = false;
    int newStatus = fCurrentStatus;
    if(ui->cbNewStatus->currentIndex() >= 0) {
        newStatus = ui->cbNewStatus->currentData().toInt();
        statusChanged = newStatus != fCurrentStatus;
    }

    if(!infoChanged && !statusChanged) {
        message_error(tr("Nothing was changed."));
        return;
    }

    if(statusChanged) {
        if(newStatus <= 0) {
            message_error(tr("Select a new status."));
            return;
        }
        if(fSold && !GiftCartStore::isSoldStatus(newStatus)) {
            message_error(tr("Sold gift card can be moved only to status %1.").arg(GiftCartStore::SOLD_CARD_STATUS));
            return;
        }

        QString error;
        if(!GiftCartStore::moveStatus(fMainWindow->fDb, fCardId, newStatus, error)) {
            message_error(error);
            return;
        }
    }

    if(infoChanged) {
        QString error;
        if(!saveInfo(newInfo, error)) {
            message_error(error);
            return;
        }
    }

    if(statusChanged && infoChanged) {
        message_info(tr("Saved."));
    } else if(statusChanged) {
        message_info(tr("Status changed."));
    } else {
        message_info(tr("Comment saved."));
    }
    accept();
}

void DlgGiftCartStatus::on_btnCancel_clicked()
{
    reject();
}
