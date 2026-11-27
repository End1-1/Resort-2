#include "dlgstoreinputdoc.h"
#include "ui_dlgstoreinputdoc.h"
#include "dlggettext.h"
#include "rnumbers.h"
#include "rmessage.h"
#include "defstore.h"
#include "cacherights.h"
#include "databaseresult.h"
#include "preferences.h"
#include "utils.h"
#include "dishestable.h"
#include <QDateTime>
#include <QHeaderView>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTableWidgetItem>

DlgStoreInputDoc::DlgStoreInputDoc(QWidget *parent) :
    BaseExtendedDialog(parent),
    ui(new Ui::DlgStoreInputDoc)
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

DlgStoreInputDoc::~DlgStoreInputDoc()
{
    delete ui;
}

void DlgStoreInputDoc::prepareToShow()
{
#ifdef QT_DEBUG
    showMaximized();
#else
    showFullScreen();
#endif
    qApp->processEvents();
    focusScan();
}

bool DlgStoreInputDoc::showDialog(QWidget *parent, int storeId, const QString &storeName,
                                  const QDate &date, int docId)
{
    if(docId <= 0 && !check_permission(pr_rest_store_input)) {
        RMessage::showError(QObject::tr("Access denied"), parent);
        return false;
    }

    DlgStoreInputDoc *d = new DlgStoreInputDoc(parent);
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

void DlgStoreInputDoc::applyReadOnly()
{
    fReadOnly = (fState != 0) || !check_permission(pr_rest_store_input);
    ui->leScan->setEnabled(!fReadOnly);
    ui->btnInvoice->setEnabled(!fReadOnly);
    ui->btnComment->setEnabled(!fReadOnly);
    ui->btnRemove->setEnabled(!fReadOnly);
    ui->btnSave->setEnabled(!fReadOnly);
    ui->labelScan->setVisible(!fReadOnly);
    ui->leScan->setVisible(!fReadOnly);
}

void DlgStoreInputDoc::refreshHeader()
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

void DlgStoreInputDoc::refreshTable()
{
    ui->tblGoods->setRowCount(0);

    for(const StoreInputLine &line : fLines) {
        const int row = ui->tblGoods->rowCount();
        ui->tblGoods->insertRow(row);
        ui->tblGoods->setItem(row, 0, new QTableWidgetItem(line.name));
        ui->tblGoods->setItem(row, 1, new QTableWidgetItem(float_str(line.qty, 3)));
        ui->tblGoods->setItem(row, 2, new QTableWidgetItem(float_str(line.price, 2)));
        ui->tblGoods->setItem(row, 3, new QTableWidgetItem(float_str(line.qty * line.price, 2)));
    }

    recountTotal();
}

void DlgStoreInputDoc::recountTotal()
{
    double total = 0;

    for(const StoreInputLine &line : fLines) {
        total += line.qty * line.price;
    }

    ui->lbTotal->setText(tr("Total") + ": " + float_str(total, 2));
}

bool DlgStoreInputDoc::loadDoc(int docId)
{
    fDbBind[":f_id"] = docId;
    DatabaseResult dh;

    if(!dh.select(fDb, "select * from r_docs where f_id=:f_id", fDbBind) || dh.rowCount() == 0) {
        message_error(tr("Invalid document number"));
        return false;
    }

    if(dh.value("f_type").toInt() != STORE_DOC_IN) {
        message_error(tr("Invalid document type"));
        return false;
    }

    fDocId = docId;
    fDate = dh.value("f_date").toDate();
    fState = dh.value("f_state").toInt();
    fInvoice = dh.value("f_inv").toString();
    fComment = dh.value("f_remarks").toString();

    fDbBind[":f_doc"] = docId;
    fDbBind[":f_store"] = fStoreId;
    DatabaseResult db;
    const QString bodySql = fStoreId > 0
            ? QString("select b.f_id, b.f_material, d.f_en, b.f_qty, b.f_price, b.f_store "
                      "from r_body b "
                      "left join r_dish d on d.f_id=b.f_material "
                      "where b.f_doc=:f_doc and b.f_sign=1 and b.f_store=:f_store "
                      "order by b.f_id")
            : QString("select b.f_id, b.f_material, d.f_en, b.f_qty, b.f_price, b.f_store "
                      "from r_body b "
                      "left join r_dish d on d.f_id=b.f_material "
                      "where b.f_doc=:f_doc and b.f_sign=1 "
                      "order by b.f_id");

    if(!db.select(fDb, bodySql, fDbBind)) {
        message_error(db.fLastError.isEmpty() ? tr("Database error") : db.fLastError);
        return false;
    }

    fLines.clear();

    for(int i = 0; i < db.rowCount(); i++) {
        if(fStoreId <= 0) {
            fStoreId = db.value(i, "f_store").toInt();
        }

        StoreInputLine line;
        line.bodyId = db.value(i, "f_id").toInt();
        line.materialId = db.value(i, "f_material").toInt();
        line.name = db.value(i, "f_en").toString();
        line.qty = db.value(i, "f_qty").toDouble();
        line.price = db.value(i, "f_price").toDouble();
        fLines.append(line);
    }

    return true;
}

QString DlgStoreInputDoc::extractBarcode(const QString &code) const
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

bool DlgStoreInputDoc::findMaterialByCode(const QString &rawCode, int &materialId, QString &name, double &price)
{
    materialId = 0;
    name.clear();
    price = 0;
    const QString code = extractBarcode(rawCode.trimmed());

    if(code.isEmpty()) {
        return false;
    }

    fDbBind[":f_code"] = code;
    DatabaseResult dr;

    if(dr.select(fDb, "select f_dish from r_dish_scancode where f_code=:f_code", fDbBind) && dr.rowCount() > 0) {
        materialId = dr.value("f_dish").toInt();
    }

    if(materialId <= 0) {
        fDbBind[":f_scancode"] = code;

        if(dr.select(fDb, "select f_id from r_dish where f_scancode=:f_scancode", fDbBind) && dr.rowCount() > 0) {
            materialId = dr.value("f_id").toInt();
        }
    }

    if(materialId <= 0) {
        fDbBind[":f_code"] = code;

        if(dr.select(fDb,
                     "select f_id from r_dish "
                     "where find_in_set(:f_code, replace(coalesce(f_scancode,''), ' ', '')) > 0",
                     fDbBind) && dr.rowCount() > 0) {
            materialId = dr.value("f_id").toInt();
        }
    }

    if(materialId <= 0 && isValidEmarkCode(rawCode)) {
        const QString gtin13 = rawCode.length() > 36 ? rawCode.mid(3, 13) : rawCode.mid(0, 13);
        fDbBind[":f_code"] = gtin13;

        if(dr.select(fDb, "select f_dish from r_dish_scancode where f_code=:f_code", fDbBind) && dr.rowCount() > 0) {
            materialId = dr.value("f_dish").toInt();
        }

        if(materialId <= 0) {
            fDbBind[":f_scancode"] = gtin13;

            if(dr.select(fDb, "select f_id from r_dish where f_scancode=:f_scancode", fDbBind) && dr.rowCount() > 0) {
                materialId = dr.value("f_id").toInt();
            }
        }
    }

    if(materialId <= 0) {
        return false;
    }

    fDbBind[":f_id"] = materialId;

    if(!dr.select(fDb, "select f_en, f_lastprice from r_dish where f_id=:f_id", fDbBind) || dr.rowCount() == 0) {
        return false;
    }

    name = dr.value("f_en").toString();
    price = dr.value("f_lastprice").toDouble();
    return true;
}

void DlgStoreInputDoc::addOrUpdateLine(int materialId, const QString &name, double qty, double price)
{
    for(int i = 0; i < fLines.count(); i++) {
        if(fLines[i].materialId == materialId) {
            fLines[i].qty += qty;

            if(price > 0.0001) {
                fLines[i].price = price;
            }

            refreshTable();
            return;
        }
    }

    StoreInputLine line;
    line.materialId = materialId;
    line.name = name;
    line.qty = qty;
    line.price = price;
    fLines.append(line);
    refreshTable();
}

void DlgStoreInputDoc::focusScan()
{
    if(!fReadOnly) {
        ui->leScan->setFocus();
        ui->leScan->selectAll();
    }
}

void DlgStoreInputDoc::on_leScan_returnPressed()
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

    int materialId = 0;
    QString name;
    double price = 0;

    if(!findMaterialByCode(code, materialId, name, price)) {
        message_error(tr("Code not found"));
        focusScan();
        return;
    }

    float qty = 0;

    if(!RNumbers::getFloat(qty, 999999, name, this) || qty < 0.001) {
        focusScan();
        return;
    }

    addOrUpdateLine(materialId, name, qty, price);
    focusScan();
}

void DlgStoreInputDoc::on_btnInvoice_clicked()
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

void DlgStoreInputDoc::on_btnComment_clicked()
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

void DlgStoreInputDoc::on_btnRemove_clicked()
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
        fDb.select("delete from r_body where f_id=:f_id", fDbBind, fDbRows);
    }

    fLines.removeAt(row);
    refreshTable();
    focusScan();
}

void DlgStoreInputDoc::on_tblGoods_cellClicked(int row, int column)
{
    if(fReadOnly || row < 0 || row >= fLines.count() || column < 1 || column > 3) {
        focusScan();
        return;
    }

    StoreInputLine &line = fLines[row];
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

bool DlgStoreInputDoc::saveDraft()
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

    for(const StoreInputLine &line : fLines) {
        if(line.qty < 0.001) {
            message_error(tr("Check the quantity of goods"));
            return false;
        }

        total += line.qty * line.price;
    }

    fDb.fDb.transaction();

    fDbBind[":f_date"] = fDate;
    fDbBind[":f_type"] = STORE_DOC_IN;
    fDbBind[":f_state"] = 0;
    fDbBind[":f_partner"] = 0;
    fDbBind[":f_inv"] = fInvoice;
    fDbBind[":f_invDate"] = fInvoice.isEmpty() ? QVariant() : QVariant(fDate);
    fDbBind[":f_amount"] = total;
    fDbBind[":f_remarks"] = fComment;
    fDbBind[":f_op"] = WORKING_USERID;
    // Qt 6 MySQL driver writes QDateTime as UTC. Bind the clock as text so local time is stored.
    fDbBind[":f_fullDate"] = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    fDbBind[":f_payment"] = 1;

    if(fDocId <= 0) {
        fDocId = fDb.insert("r_docs", fDbBind);

        if(fDocId <= 0) {
            fDb.fDb.rollback();
            message_error(fDb.fLastError);
            return false;
        }
    } else if(!fDb.update("r_docs", fDbBind, where_id(fDocId))) {
        fDb.fDb.rollback();
        message_error(fDb.fLastError);
        return false;
    }

    QJsonObject jdoc;
    QJsonArray jgoods;
    jdoc["f_date"] = fDate.toString("yyyy-MM-dd");
    jdoc["f_type"] = STORE_DOC_IN;
    jdoc["f_state"] = 0;
    jdoc["f_partner"] = 0;
    jdoc["f_inv"] = fInvoice;
    jdoc["f_invDate"] = fDate.toString("yyyy-MM-dd");
    jdoc["f_amount"] = total;
    jdoc["f_remarks"] = fComment;
    jdoc["f_op"] = WORKING_USERID;
    jdoc["f_fulldate"] = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
    jdoc["f_payment"] = 1;

    for(int i = 0; i < fLines.count(); i++) {
        StoreInputLine &line = fLines[i];
        fDbBind[":f_doc"] = fDocId;
        fDbBind[":f_store"] = fStoreId;
        fDbBind[":f_material"] = line.materialId;
        fDbBind[":f_sign"] = 1;
        fDbBind[":f_qty"] = line.qty;
        fDbBind[":f_price"] = line.price;
        fDbBind[":f_total"] = line.qty * line.price;
        fDbBind[":f_vat"] = 0;

        QJsonObject jg;
        jg["f_doc"] = fDocId;
        jg["f_store"] = fStoreId;
        jg["f_material"] = line.materialId;
        jg["f_sign"] = 1;
        jg["f_qty"] = line.qty;
        jg["f_price"] = line.price;
        jg["f_total"] = line.qty * line.price;
        jg["f_vat"] = 0;
        jgoods.append(jg);

        if(line.bodyId <= 0) {
            const int newId = fDb.insert("r_body", fDbBind);

            if(newId < 0) {
                fDb.fDb.rollback();
                message_error(fDb.fLastError);
                return false;
            }

            line.bodyId = newId;
        } else if(!fDb.update("r_body", fDbBind, where_id(line.bodyId))) {
            fDb.fDb.rollback();
            message_error(fDb.fLastError);
            return false;
        }

        if(line.price > 0.0001) {
            fDbBind[":f_lastprice"] = line.price;
            fDb.update("r_dish", fDbBind, where_id(line.materialId));
        }
    }

    jdoc["goods"] = jgoods;
    fDbBind[":f_doc"] = fDocId;
    fDbBind[":f_body"] = QString(QJsonDocument(jdoc).toJson(QJsonDocument::Compact));
    fDb.insert("r_docs_json", fDbBind);

    fDb.fDb.commit();
    fState = 0;
    refreshHeader();
    refreshTable();
    return true;
}

void DlgStoreInputDoc::on_btnSave_clicked()
{
    if(!saveDraft()) {
        focusScan();
        return;
    }

    message_info(tr("Draft saved"));
    focusScan();
}

void DlgStoreInputDoc::on_btnBack_clicked()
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
