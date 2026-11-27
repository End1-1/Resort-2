#include "dlginventoryinputdoc.h"
#include "ui_dlginventoryinputdoc.h"
#include "dlggettext.h"
#include "rnumbers.h"
#include "rmessage.h"
#include "cacherights.h"
#include "databaseresult.h"
#include "preferences.h"
#include "utils.h"
#include "dishestable.h"
#include <QHeaderView>
#include <QTableWidgetItem>

DlgInventoryInputDoc::DlgInventoryInputDoc(QWidget *parent) :
    BaseExtendedDialog(parent),
    ui(new Ui::DlgInventoryInputDoc)
{
    ui->setupUi(this);
    ui->tblGoods->setColumnWidth(0, 520);
    ui->tblGoods->setColumnWidth(1, 120);
    ui->tblGoods->setColumnWidth(2, 120);
    ui->tblGoods->setColumnWidth(3, 140);
    ui->tblGoods->verticalHeader()->setDefaultSectionSize(48);
    ui->tblGoods->setStyleSheet(
        "QTableWidget#tblGoods::item:selected { background-color: #008000; color: white; }"
        "QTableWidget#tblGoods { selection-background-color: #008000; selection-color: white; }");
}

DlgInventoryInputDoc::~DlgInventoryInputDoc()
{
    delete ui;
}

void DlgInventoryInputDoc::prepareToShow()
{
#ifdef QT_DEBUG
    showMaximized();
#else
    showFullScreen();
#endif
    qApp->processEvents();
    focusScan();
}

bool DlgInventoryInputDoc::showDialog(QWidget *parent, int storeId, const QString &storeName,
                                      const QDate &date, int docId)
{
    if(docId <= 0 && !check_permission(pr_rest_inventory)) {
        RMessage::showError(QObject::tr("Access denied"), parent);
        return false;
    }

    DlgInventoryInputDoc *d = new DlgInventoryInputDoc(parent);
    d->fStoreId = storeId;
    d->fStoreName = storeName;
    d->fDate = date;
    d->fDocId = docId;
    d->fState = 0;
    d->fReadOnly = false;

    if(docId > 0) {
        if(!d->loadDoc(docId)) {
            delete d;
            return false;
        }
    }

    d->refreshHeader();
    d->refreshTable();
    d->applyReadOnly();
    d->prepareToShow();
    const int result = d->exec();
    delete d;
    return result == QDialog::Accepted;
}

void DlgInventoryInputDoc::applyReadOnly()
{
    fReadOnly = (fState != 0) || !check_permission(pr_rest_inventory);
    ui->leScan->setEnabled(!fReadOnly);
    ui->btnInvoice->setEnabled(!fReadOnly);
    ui->btnComment->setEnabled(!fReadOnly);
    ui->btnRemove->setEnabled(!fReadOnly);
    ui->btnSave->setEnabled(!fReadOnly);
    ui->labelScan->setVisible(!fReadOnly);
    ui->leScan->setVisible(!fReadOnly);
}

void DlgInventoryInputDoc::refreshHeader()
{
    if(fDocId > 0) {
        ui->lbDoc->setText(tr("Document") + QString(" #%1").arg(fDocId));
    } else {
        ui->lbDoc->setText(tr("New document"));
    }

    ui->lbState->setText(fState == 0 ? tr("Draft") : tr("Saved"));
    ui->lbStore->setText(tr("Store") + ": " + fStoreName);
    ui->lbDate->setText(tr("Date") + ": " + fDate.toString(def_date_format));
    ui->btnInvoice->setText(fInvoice.isEmpty() ? tr("Invoice") : (tr("Invoice") + ": " + fInvoice));
    ui->btnComment->setText(fComment.isEmpty() ? tr("Comment") : (tr("Comment") + ": " + fComment));
    recountTotal();
}

void DlgInventoryInputDoc::refreshTable()
{
    ui->tblGoods->setRowCount(0);

    for(const InventoryInputLine &line : fLines) {
        const int row = ui->tblGoods->rowCount();
        ui->tblGoods->insertRow(row);
        ui->tblGoods->setItem(row, 0, new QTableWidgetItem(line.name));
        ui->tblGoods->setItem(row, 1, new QTableWidgetItem(float_str(line.qty, 3)));
        ui->tblGoods->setItem(row, 2, new QTableWidgetItem(float_str(line.price, 2)));
        ui->tblGoods->setItem(row, 3, new QTableWidgetItem(float_str(line.qty * line.price, 2)));
    }

    recountTotal();
}

void DlgInventoryInputDoc::recountTotal()
{
    double total = 0;

    for(const InventoryInputLine &line : fLines) {
        total += line.qty * line.price;
    }

    ui->lbTotal->setText(tr("Total") + ": " + float_str(total, 2));
}

bool DlgInventoryInputDoc::loadDoc(int docId)
{
    fDbBind[":f_id"] = docId;
    DatabaseResult dh;

    if(!dh.select(fDb, "select * from st_header where f_id=:f_id", fDbBind) || dh.rowCount() == 0) {
        message_error(tr("Invalid document number"));
        return false;
    }

    fDocId = docId;
    fDate = dh.value("f_date").toDate();
    fStoreId = dh.value("f_store").toInt();
    fState = dh.value("f_state").toInt();
    fInvoice = dh.value("f_inv").toString();
    fComment = dh.value("f_remarks").toString();

    fDbBind[":f_doc"] = docId;
    DatabaseResult db;

    if(!db.select(fDb,
                  "select st.f_id, st.f_goods, d.f_en, st.f_qty, st.f_amount "
                  "from st_body st "
                  "left join r_dish d on d.f_id=st.f_goods "
                  "where st.f_doc=:f_doc "
                  "order by st.f_id",
                  fDbBind)) {
        message_error(db.fLastError.isEmpty() ? tr("Database error") : db.fLastError);
        return false;
    }

    fLines.clear();

    for(int i = 0; i < db.rowCount(); i++) {
        InventoryInputLine line;
        line.bodyId = db.value(i, "f_id").toInt();
        line.goodsId = db.value(i, "f_goods").toInt();
        line.name = db.value(i, "f_en").toString();
        line.qty = db.value(i, "f_qty").toDouble();
        const double amount = db.value(i, "f_amount").toDouble();
        line.price = line.qty > 0.0001 ? (amount / line.qty) : 0;
        fLines.append(line);
    }

    return true;
}

QString DlgInventoryInputDoc::extractBarcode(const QString &code) const
{
    if(code.length() < 29) {
        return code;
    }

    if(code.mid(0, 8) == "01000000") {
        return code.mid(8, 8);
    }

    if(code.mid(0, 6) == "000000") {
        return code.mid(6, 8);
    }

    if(code.mid(0, 3) == "010") {
        return code.mid(3, 13);
    }

    if(code.length() > 36) {
        return code.mid(3, 13);
    }

    return code.mid(0, 13);
}

bool DlgInventoryInputDoc::findGoodsByCode(const QString &rawCode, int &goodsId, QString &name, double &price)
{
    goodsId = 0;
    name.clear();
    price = 0;
    const QString code = extractBarcode(rawCode.trimmed());

    if(code.isEmpty()) {
        return false;
    }

    fDbBind[":f_code"] = code;
    DatabaseResult dr;

    if(dr.select(fDb, "select f_dish from r_dish_scancode where f_code=:f_code", fDbBind) && dr.rowCount() > 0) {
        goodsId = dr.value("f_dish").toInt();
    }

    if(goodsId <= 0) {
        fDbBind[":f_scancode"] = code;

        if(dr.select(fDb, "select f_id from r_dish where f_scancode=:f_scancode", fDbBind) && dr.rowCount() > 0) {
            goodsId = dr.value("f_id").toInt();
        }
    }

    if(goodsId <= 0 && isValidEmarkCode(rawCode)) {
        const QString gtin13 = rawCode.length() > 36 ? rawCode.mid(3, 13) : rawCode.mid(0, 13);
        fDbBind[":f_code"] = gtin13;

        if(dr.select(fDb, "select f_dish from r_dish_scancode where f_code=:f_code", fDbBind) && dr.rowCount() > 0) {
            goodsId = dr.value("f_dish").toInt();
        }

        if(goodsId <= 0) {
            fDbBind[":f_scancode"] = gtin13;

            if(dr.select(fDb, "select f_id from r_dish where f_scancode=:f_scancode", fDbBind) && dr.rowCount() > 0) {
                goodsId = dr.value("f_id").toInt();
            }
        }
    }

    if(goodsId <= 0) {
        return false;
    }

    fDbBind[":f_id"] = goodsId;

    if(!dr.select(fDb, "select f_en, f_lastprice from r_dish where f_id=:f_id", fDbBind) || dr.rowCount() == 0) {
        return false;
    }

    name = dr.value("f_en").toString();
    price = dr.value("f_lastprice").toDouble();
    return true;
}

void DlgInventoryInputDoc::addOrUpdateLine(int goodsId, const QString &name, double qty, double price)
{
    for(int i = 0; i < fLines.count(); i++) {
        if(fLines[i].goodsId == goodsId) {
            fLines[i].qty += qty;

            if(price > 0.0001) {
                fLines[i].price = price;
            }

            refreshTable();
            return;
        }
    }

    InventoryInputLine line;
    line.goodsId = goodsId;
    line.name = name;
    line.qty = qty;
    line.price = price;
    fLines.append(line);
    refreshTable();
}

void DlgInventoryInputDoc::focusScan()
{
    if(!fReadOnly) {
        ui->leScan->setFocus();
        ui->leScan->selectAll();
    }
}

void DlgInventoryInputDoc::on_leScan_returnPressed()
{
    if(fReadOnly) {
        return;
    }

    const QString code = ui->leScan->text().trimmed();
    ui->leScan->clear();

    if(code.isEmpty()) {
        focusScan();
        return;
    }

    int goodsId = 0;
    QString name;
    double price = 0;

    if(!findGoodsByCode(code, goodsId, name, price)) {
        message_error(tr("Code not found"));
        focusScan();
        return;
    }

    float qty = 0;

    if(!RNumbers::getFloat(qty, 999999, name, this) || qty < 0.001) {
        focusScan();
        return;
    }

    addOrUpdateLine(goodsId, name, qty, price);
    focusScan();
}

void DlgInventoryInputDoc::on_btnInvoice_clicked()
{
    if(fReadOnly) {
        return;
    }

    QString text = fInvoice;

    if(!DlgGetText::getText(text, text)) {
        focusScan();
        return;
    }

    fInvoice = text.trimmed();
    refreshHeader();
    focusScan();
}

void DlgInventoryInputDoc::on_btnComment_clicked()
{
    if(fReadOnly) {
        return;
    }

    QString text = fComment;

    if(!DlgGetText::getText(text, text)) {
        focusScan();
        return;
    }

    fComment = text.trimmed();
    refreshHeader();
    focusScan();
}

void DlgInventoryInputDoc::on_btnRemove_clicked()
{
    if(fReadOnly) {
        return;
    }

    const int row = ui->tblGoods->currentRow();

    if(row < 0 || row >= fLines.count()) {
        message_error(tr("Select row"));
        focusScan();
        return;
    }

    if(!message_question(tr("Remove selected row?"))) {
        focusScan();
        return;
    }

    const int bodyId = fLines.at(row).bodyId;

    if(bodyId > 0) {
        fDbBind[":f_id"] = bodyId;
        fDb.select("delete from st_body where f_id=:f_id", fDbBind, fDbRows);
    }

    fLines.removeAt(row);
    refreshTable();
    focusScan();
}

void DlgInventoryInputDoc::on_tblGoods_cellClicked(int row, int column)
{
    if(fReadOnly || row < 0 || row >= fLines.count() || column < 1 || column > 3) {
        focusScan();
        return;
    }

    InventoryInputLine &line = fLines[row];
    const QString title = line.name;

    if(column == 1) {
        float qty = static_cast<float>(line.qty);

        if(!RNumbers::getFloat(qty, 999999, title, this) || qty < 0.001) {
            focusScan();
            return;
        }

        line.qty = qty;
    } else if(column == 2) {
        float price = static_cast<float>(line.price);

        if(!RNumbers::getFloat(price, 999999999, title, this)) {
            focusScan();
            return;
        }

        line.price = price;
    } else if(column == 3) {
        float total = static_cast<float>(line.qty * line.price);

        if(!RNumbers::getFloat(total, 999999999, title, this)) {
            focusScan();
            return;
        }

        if(line.qty < 0.001) {
            focusScan();
            return;
        }

        line.price = total / line.qty;
    }

    refreshTable();
    focusScan();
}

bool DlgInventoryInputDoc::saveDraft()
{
    if(fReadOnly) {
        message_error(tr("Saved documents are read-only"));
        return false;
    }

    if(fStoreId <= 0) {
        message_error(tr("Store is not selected"));
        return false;
    }

    if(fLines.isEmpty()) {
        message_error(tr("Goods list cannot be empty"));
        return false;
    }

    double total = 0;

    for(const InventoryInputLine &line : fLines) {
        if(line.qty < 0.001) {
            message_error(tr("Check the quantity of goods"));
            return false;
        }

        total += line.qty * line.price;
    }

    fDb.fDb.transaction();

    if(fDocId <= 0) {
        fDbBind.clear();
        fDbBind[":f_date"] = fDate;
        fDbBind[":f_store"] = fStoreId;
        fDbBind[":f_amount"] = total;
        fDbBind[":f_state"] = 0;
        fDbBind[":f_inv"] = fInvoice;
        fDbBind[":f_remarks"] = fComment;
        fDbBind[":f_op"] = WORKING_USERID;
        fDocId = fDb.insert("st_header", fDbBind);

        if(fDocId <= 0) {
            fDb.fDb.rollback();
            message_error(fDb.fLastError.isEmpty()
                          ? tr("Database error. Ensure st_header has f_state, f_inv, f_remarks, f_op columns.")
                          : fDb.fLastError);
            return false;
        }
    } else {
        fDbBind[":f_date"] = fDate;
        fDbBind[":f_store"] = fStoreId;
        fDbBind[":f_amount"] = total;
        fDbBind[":f_state"] = 0;
        fDbBind[":f_inv"] = fInvoice;
        fDbBind[":f_remarks"] = fComment;
        fDbBind[":f_op"] = WORKING_USERID;

        if(!fDb.update("st_header", fDbBind, where_id(fDocId))) {
            fDb.fDb.rollback();
            message_error(fDb.fLastError);
            return false;
        }
    }

    fDbBind[":f_doc"] = fDocId;
    fDb.select("delete from st_body where f_doc=:f_doc", fDbBind, fDbRows);

    for(int i = 0; i < fLines.count(); i++) {
        InventoryInputLine &line = fLines[i];
        fDbBind[":f_doc"] = fDocId;
        fDbBind[":f_goods"] = line.goodsId;
        fDbBind[":f_qty"] = line.qty;
        fDbBind[":f_amount"] = line.qty * line.price;
        const int newId = fDb.insert("st_body", fDbBind);

        if(newId < 0) {
            fDb.fDb.rollback();
            message_error(fDb.fLastError);
            return false;
        }

        line.bodyId = newId;
    }

    fDb.fDb.commit();
    fState = 0;
    refreshHeader();
    refreshTable();
    return true;
}

void DlgInventoryInputDoc::on_btnSave_clicked()
{
    if(!saveDraft()) {
        focusScan();
        return;
    }

    message_info(tr("Draft saved"));
    focusScan();
}

void DlgInventoryInputDoc::on_btnBack_clicked()
{
    if(!fReadOnly && !fLines.isEmpty()) {
        if(message_question(tr("Save draft before exit?"))) {
            if(!saveDraft()) {
                focusScan();
                return;
            }
        }
    }

    accept();
}
