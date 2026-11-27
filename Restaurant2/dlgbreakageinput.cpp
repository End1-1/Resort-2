#include "dlgbreakageinput.h"
#include "ui_dlgbreakageinput.h"
#include "dlgbreakageinputdoc.h"
#include "dlgdate.h"
#include "dlglist.h"
#include "defrest.h"
#include "cacherights.h"
#include "rmessage.h"
#include "databaseresult.h"
#include "utils.h"
#include <QHeaderView>
#include <QTableWidgetItem>

DlgBreakageInput::DlgBreakageInput(QWidget *parent) :
    BaseExtendedDialog(parent),
    ui(new Ui::DlgBreakageInput)
{
    ui->setupUi(this);
    fDate = QDate::currentDate();
    ui->btnDate->setText(fDate.toString(def_date_format));
    ui->tblDocs->setColumnWidth(0, 90);
    ui->tblDocs->setColumnWidth(1, 120);
    ui->tblDocs->setColumnWidth(2, 130);
    ui->tblDocs->setColumnWidth(3, 120);
    ui->tblDocs->verticalHeader()->setDefaultSectionSize(48);
    ui->tblDocs->setStyleSheet(
        "QTableWidget#tblDocs::item:selected { background-color: #008000; color: white; }"
        "QTableWidget#tblDocs { selection-background-color: #008000; selection-color: white; }");
    ui->btnNew->setEnabled(check_permission(pr_rest_breakage));
}

DlgBreakageInput::~DlgBreakageInput()
{
    delete ui;
}

void DlgBreakageInput::prepareToShow()
{
#ifdef QT_DEBUG
    showMaximized();
#else
    showFullScreen();
#endif
    qApp->processEvents();
}

void DlgBreakageInput::showDialog(QWidget *parent)
{
    DlgBreakageInput *d = new DlgBreakageInput(parent);
    d->prepareToShow();
    d->exec();
    delete d;
}

QString DlgBreakageInput::branchStoresSql() const
{
    return QString(
               "select distinct s.f_id, s.f_name "
               "from r_branch_storemap m "
               "inner join r_store s on s.f_id=m.f_alias "
               "where m.f_branch=%1 and s.f_state=1 "
               "order by s.f_name")
           .arg(defrest(dr_branch).toInt());
}

bool DlgBreakageInput::ensureStoreSelected()
{
    if(fStoreId > 0) {
        return true;
    }

    message_error(tr("Select store"));
    return false;
}

void DlgBreakageInput::on_btnDate_clicked()
{
    QDate date = fDate;

    if(!DlgDate::getDate(date)) {
        return;
    }

    fDate = date;
    ui->btnDate->setText(fDate.toString(def_date_format));
    refreshList();
}

void DlgBreakageInput::on_btnStore_clicked()
{
    QString name;
    QVariant result;

    if(!DlgList::getValue(tr("Store"), name, result, branchStoresSql())) {
        return;
    }

    fStoreId = result.toInt();
    fStoreName = name;
    ui->btnStore->setText(fStoreName);
    refreshList();
}

void DlgBreakageInput::on_btnRefresh_clicked()
{
    refreshList();
}

void DlgBreakageInput::refreshList()
{
    ui->tblDocs->setRowCount(0);

    if(!ensureStoreSelected()) {
        return;
    }

    fDbBind[":f_date"] = fDate;
    fDbBind[":f_store"] = fStoreId;
    DatabaseResult dr;

    if(!dr.select(fDb,
                  "select e.f_id, e.f_date, ds.f_name as f_state_name, "
                  "e.f_amount, e.f_remarks, e.f_state "
                  "from r_breakage_header e "
                  "left join r_doc_state ds on ds.f_id=e.f_state "
                  "where e.f_date=:f_date and e.f_store=:f_store "
                  "order by e.f_id desc",
                  fDbBind)) {
        message_error(dr.fLastError.isEmpty()
                      ? tr("Database error. Create table r_breakage_header.")
                      : dr.fLastError);
        return;
    }

    for(int i = 0; i < dr.rowCount(); i++) {
        const int row = ui->tblDocs->rowCount();
        ui->tblDocs->insertRow(row);
        auto *idItem = new QTableWidgetItem(dr.value(i, "f_id").toString());
        idItem->setData(Qt::UserRole, dr.value(i, "f_id").toInt());
        idItem->setData(Qt::UserRole + 1, dr.value(i, "f_state").toInt());
        ui->tblDocs->setItem(row, 0, idItem);
        ui->tblDocs->setItem(row, 1, new QTableWidgetItem(dr.value(i, "f_date").toDate().toString(def_date_format)));
        ui->tblDocs->setItem(row, 2, new QTableWidgetItem(dr.value(i, "f_state_name").toString()));
        ui->tblDocs->setItem(row, 3, new QTableWidgetItem(float_str(dr.value(i, "f_amount").toDouble(), 2)));
        ui->tblDocs->setItem(row, 4, new QTableWidgetItem(dr.value(i, "f_remarks").toString()));
    }
}

int DlgBreakageInput::selectedDocId() const
{
    const int row = ui->tblDocs->currentRow();

    if(row < 0) {
        return 0;
    }

    QTableWidgetItem *item = ui->tblDocs->item(row, 0);
    return item ? item->data(Qt::UserRole).toInt() : 0;
}

void DlgBreakageInput::openDoc(int docId)
{
    if(!ensureStoreSelected()) {
        return;
    }

    DlgBreakageInputDoc::showDialog(this, fStoreId, fStoreName, fDate, docId);
    refreshList();
}

void DlgBreakageInput::on_btnNew_clicked()
{
    if(!check_permission(pr_rest_breakage)) {
        message_error(tr("Access denied"));
        return;
    }

    openDoc(0);
}

void DlgBreakageInput::on_btnOpen_clicked()
{
    const int docId = selectedDocId();

    if(docId <= 0) {
        message_error(tr("Select document"));
        return;
    }

    openDoc(docId);
}

void DlgBreakageInput::on_tblDocs_cellDoubleClicked(int row, int column)
{
    Q_UNUSED(column)

    if(row < 0) {
        return;
    }

    QTableWidgetItem *item = ui->tblDocs->item(row, 0);

    if(!item) {
        return;
    }

    openDoc(item->data(Qt::UserRole).toInt());
}

void DlgBreakageInput::on_btnClose_clicked()
{
    reject();
}
