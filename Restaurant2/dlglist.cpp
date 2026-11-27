#include "dlglist.h"
#include "ui_dlglist.h"
#include <QListWidgetItem>

DlgList::DlgList(QWidget *parent) :
    BaseExtendedDialog(parent),
    ui(new Ui::DlgList)
{
    ui->setupUi(this);
    ui->lst->setStyleSheet(
        "QListWidget::item:selected { background-color: #008000; color: white; }"
        "QListWidget { selection-background-color: #008000; selection-color: white; }");

    connect(ui->wKbd, &RKeyboard::textChanged, this, [this](const QString &text) {
        ui->leFilter->setText(text);
        applyFilter(text);
    });

    connect(ui->wKbd, &RKeyboard::accepted, this, [this]() {
        ui->btnOk->click();
    });

    connect(ui->wKbd, &RKeyboard::rejected, this, [this]() {
        reject();
    });

    connect(ui->lst, &QListWidget::itemClicked, this, [this](QListWidgetItem *item) {
        if(item) {
            ui->lst->setCurrentItem(item);
        }
    });

    connect(ui->lst, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem *item) {
        if(!item) {
            return;
        }
        ui->lst->setCurrentItem(item);
        on_btnOk_clicked();
    });
}

DlgList::~DlgList()
{
    delete ui;
}

bool DlgList::getValue(const QString &caption, QString &name, QVariant &result, const QString &sql)
{
    bool r = false;
    DlgList *d = new DlgList();
    d->ui->lbCaption->setText(caption);
    d->build(sql);
#ifdef QT_DEBUG
    d->showMaximized();
#else
    d->showFullScreen();
#endif
    if(d->exec() == QDialog::Accepted) {
        result = d->fResult;
        name = d->fName;
        r = true;
    }
    delete d;
    return r;
}

void DlgList::on_btnCancel_clicked()
{
    reject();
}

void DlgList::applyFilter(const QString &text)
{
    for(int i = 0; i < ui->lst->count(); i++) {
        QListWidgetItem *item = ui->lst->item(i);
        if(text.isEmpty()) {
            item->setHidden(false);
            continue;
        }
        item->setHidden(!item->text().contains(text, Qt::CaseInsensitive));
    }
}

void DlgList::build(const QString &sql)
{
    fDb.select(sql, fDbBind, fDbRows);
    foreach_rows {
        QListWidgetItem *item = new QListWidgetItem(ui->lst);
        item->setData(Qt::UserRole, it->at(0));
        item->setText(it->at(1).toString());
        item->setSizeHint(QSize(0, 56));
        ui->lst->addItem(item);
    }
}

void DlgList::on_btnOk_clicked()
{
    QListWidgetItem *item = ui->lst->currentItem();
    if(!item || item->isHidden()) {
        return;
    }
    fName = item->text();
    fResult = item->data(Qt::UserRole);
    accept();
}
