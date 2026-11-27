#include "dlgshowstorage.h"
#include "ui_dlgshowstorage.h"
#include "dlglist.h"
#include "defrest.h"
#include "rmessage.h"
#include "databaseresult.h"
#include "defines.h"
#include "utils.h"
#include "rkeyboard.h"
#include <QHeaderView>
#include <QTableWidgetItem>

DlgShowStorage::DlgShowStorage(QWidget *parent) :
    BaseExtendedDialog(parent),
    ui(new Ui::DlgShowStorage)
{
    ui->setupUi(this);
    ui->tblStock->setColumnWidth(0, 260);
    ui->tblStock->setColumnWidth(1, 520);
    ui->tblStock->setColumnWidth(2, 120);
    ui->tblStock->verticalHeader()->setDefaultSectionSize(48);
    ui->tblStock->horizontalHeader()->setStretchLastSection(false);
    ui->tblStock->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    ui->tblStock->setStyleSheet(
        "QTableWidget#tblStock::item:selected { background-color: #008000; color: white; }"
        "QTableWidget#tblStock { selection-background-color: #008000; selection-color: white; }");

    connect(ui->wKbd, &RKeyboard::textChanged, this, [this](const QString &text) {
        ui->leFilter->setText(text);
        applyFilter(text);
    });
    connect(ui->wKbd, &RKeyboard::rejected, this, &DlgShowStorage::on_btnClose_clicked);
}

DlgShowStorage::~DlgShowStorage()
{
    delete ui;
}

void DlgShowStorage::prepareToShow()
{
#ifdef QT_DEBUG
    showMaximized();
#else
    showFullScreen();
#endif
    qApp->processEvents();
}

void DlgShowStorage::showDialog(QWidget *parent)
{
    DlgShowStorage *d = new DlgShowStorage(parent);
    DatabaseResult dr;
    QMap<QString, QVariant> bind;

    if(!dr.select(d->fDb, d->branchStoresSql(), bind) || dr.rowCount() == 0) {
        RMessage::showError(QObject::tr("No stores mapped for this branch (r_branch_storemap)"), parent);
        delete d;
        return;
    }

    d->prepareToShow();
    d->exec();
    delete d;
}

QString DlgShowStorage::branchStoresSql() const
{
    return QString(
               "select distinct s.f_id, s.f_name "
               "from r_branch_storemap m "
               "inner join r_store s on s.f_id=m.f_alias "
               "where m.f_branch=%1 and s.f_state=1 "
               "order by s.f_name")
           .arg(defrest(dr_branch).toInt());
}

bool DlgShowStorage::ensureStoreSelected()
{
    if(fStoreId > 0) {
        return true;
    }

    message_error(tr("Select store"));
    return false;
}

void DlgShowStorage::on_btnStore_clicked()
{
    QString name;
    QVariant result;

    if(!DlgList::getValue(tr("Store"), name, result, branchStoresSql())) {
        return;
    }

    fStoreId = result.toInt();
    fStoreName = name;
    ui->btnStore->setText(fStoreName);
    ui->wKbd->clearText();
    ui->leFilter->clear();
    refreshList();
}

void DlgShowStorage::on_btnRefresh_clicked()
{
    refreshList();
}

void DlgShowStorage::refreshList()
{
    ui->tblStock->setRowCount(0);

    if(!ensureStoreSelected()) {
        return;
    }

    fDbBind[":f_store"] = fStoreId;
    DatabaseResult dr;
    const QString query = QString(
                              "select dt.f_%1 as f_group, d.f_%1 as f_material, "
                              "sum(b.f_qty*b.f_sign) as f_qty "
                              "from r_store_acc b "
                              "inner join r_docs bd on bd.f_id=b.f_doc "
                              "left join r_dish d on d.f_id=b.f_goods "
                              "left join r_dish_type dt on dt.f_id=d.f_type "
                              "where b.f_store=:f_store and bd.f_state=1 "
                              "group by b.f_goods, dt.f_%1, d.f_%1 "
                              "having abs(sum(b.f_qty*b.f_sign)) > 0.001 "
                              "order by 1, 2")
                          .arg(def_lang);

    if(!dr.select(fDb, query, fDbBind)) {
        message_error(dr.fLastError.isEmpty() ? tr("Database error") : dr.fLastError);
        return;
    }

    for(int i = 0; i < dr.rowCount(); i++) {
        const int row = ui->tblStock->rowCount();
        ui->tblStock->insertRow(row);
        ui->tblStock->setItem(row, 0, new QTableWidgetItem(dr.value(i, "f_group").toString()));
        ui->tblStock->setItem(row, 1, new QTableWidgetItem(dr.value(i, "f_material").toString()));
        auto *qtyItem = new QTableWidgetItem(float_str(dr.value(i, "f_qty").toDouble(), 3));
        qtyItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        ui->tblStock->setItem(row, 2, qtyItem);
    }

    applyFilter(ui->leFilter->text());
}

void DlgShowStorage::applyFilter(const QString &text)
{
    for(int i = 0; i < ui->tblStock->rowCount(); i++) {
        if(text.isEmpty()) {
            ui->tblStock->setRowHidden(i, false);
            continue;
        }

        const QString group = ui->tblStock->item(i, 0) ? ui->tblStock->item(i, 0)->text() : QString();
        const QString material = ui->tblStock->item(i, 1) ? ui->tblStock->item(i, 1)->text() : QString();
        const bool match = group.contains(text, Qt::CaseInsensitive)
                           || material.contains(text, Qt::CaseInsensitive);
        ui->tblStock->setRowHidden(i, !match);
    }
}

void DlgShowStorage::on_btnClose_clicked()
{
    reject();
}
