#include "rerestdish.h"
#include "ui_rerestdish.h"
#include "dlgtracking.h"
#include "eqcheckbox.h"
#include "eqcombobox.h"
#include "dwselectorunit.h"
#include "cachedish.h"
#include "databaseresult.h"
#include "defines.h"
#include "message.h"
#ifdef RESORT_AUDIT_LOG
#include "resortlog.h"
#endif
#include <QColorDialog>
#include <QFileDialog>
#include <QBuffer>
#include <QInputDialog>

#define SEL_DISH 1
#define SEL_UNIT 2

enum MenuTableColumn {
    MENU_COL_ENABLED = 0,
    MENU_COL_REC_ID = 1,
    MENU_COL_MENU_ID = 2,
    MENU_COL_MENU_NAME = 3,
    MENU_COL_PRICE = 4,
    MENU_COL_PRINT1 = 5
};

QList<QPair<QString, QString> > RERestDish::fModifiersClipboard;

RERestDish::RERestDish(QList<QVariant>& values, QWidget *parent) :
    RowEditorDialog(values, TRACK_DISH, parent),
    ui(new Ui::RERestDish)
{
    ui->setupUi(this);
    ui->leTextColor->setText("-16777216");
    addWidget(ui->leCode, "Code");
    addWidget(ui->leDishPart, "dishpart");
    addWidget(ui->leDefStore, "Store code");
    addWidget(ui->leDefStoreName, "Store name");
    addWidget(ui->leTypeCode, "");
    addWidget(ui->leTypeName, "Type");
    addWidget(ui->leNameAm, "Name");
    addWidget(ui->leArmSoftName, "ՀԾ անվանում");
    addWidget(ui->teAm, "Text");
    addWidget(ui->leBgColor, "Backgroun color");
    addWidget(ui->leTextColor, "Text color");
    addWidget(ui->leQueue, "Queue");
    addWidget(ui->leADGT, "ADGT");
    addWidget(ui->leArmSoft, "ArmSoft code");
    addWidget(ui->leLastPrice, "Last input price");
    addWidget(ui->leUnitCode, "Unit code");
    addWidget(ui->leUnitName, "Unit name");
    addWidget(ui->leMinReminder, "Min reminder");
    addWidget(ui->leFiscalDebt, "Fiscal debt");
    addWidget(ui->leBarcode, "Barcode");
    addWidget(ui->chNeedEmark, "Emarks needed");
    addWidget(ui->chIsEnabled, "Enabled");
    addWidget(ui->chFixedAsset, "Հիմնական միջոց");
    /*
    addWidget(ui->leDefStore, "Def store name");
    addWidget(ui->leDefStoreName, "Def store name");*/
    fTable = "r_dish";
    ui->leQueue->setValidator(new QIntValidator());
    Utils::tableSetColumnWidths(ui->tblMenu, ui->tblMenu->columnCount(),
                                30, 0, 0, 160, 80, 120);
    fDb.select("select f_name from r_printers order by f_id", fDbBind, fDbRows);
    foreach_rows {
        fPrinterNames << it->at(0).toString();
    }
    fDb.select(QString("select f_id, f_%1 from r_menu_names where f_enabled=1 order by f_id").arg(def_lang),
               fDbBind, fDbRows);
    ui->tblMenu->setRowCount(fDbRows.count());
    int row = 0;
    foreach_rows {
        QCheckBox* check = new QCheckBox(this);
        check->setChecked(false);
        ui->tblMenu->setCellWidget(row, 0, check);
        fTrackControl->addWidget(check, "Checkbox of " + it->at(1).toString());

        for(int i = 1; i < ui->tblMenu->columnCount(); i++) {
            if(i == MENU_COL_PRINT1) {
                createPrinterCombo(row, it->at(1).toString());
                continue;
            }
            EQLineEdit *l = createLineEdit(row, i);

            switch(i) {
            case MENU_COL_MENU_ID:
                l->setText(it->at(0).toString());
                break;

            case MENU_COL_MENU_NAME:
                l->setText(it->at(1).toString());
                l->setReadOnly(true);
                break;

            case MENU_COL_PRICE:
                fTrackControl->addWidget(l, "Price for " + it->at(1).toString());
                break;
            }
        }

        row++;
    }
    Utils::tableSetColumnWidths(ui->tblModifier, ui->tblModifier->columnCount(), 0, 0, 300, 30);
    fDockType = new DWSelectorDishType(this);
    fDockType->configure();
    fDockType->setSelector(ui->leTypeCode);
    fImageChanged = false;
    fImageLoaded = false;
    connect(fDockType, SIGNAL(dishType(CI_RestDishType*)), this, SLOT(dishType(CI_RestDishType*)));
    connect(ui->tabPage, SIGNAL(currentChanged(int)), this, SLOT(tabPageIndexChanged(int)));
    fDockDish = new DWSelectorDish(this);
    fDockDish->configure();
    fDockDish->setDialog(this, SEL_DISH);
    DWSelectorUnit *fDockUnit = new DWSelectorUnit(this);
    fDockUnit->configure();
    fDockUnit->setSelector(ui->leUnitCode);
    fDockUnit->setDialog(this, SEL_UNIT);
    fRestStore = new DWSelectorRestStore(this);
    fRestStore->configure();
    fRestStore->setSelector(ui->leDefStore);
    connect(fRestStore, SIGNAL(store(CI_RestStore*)), this, SLOT(store2(CI_RestStore*)));
    fCacheId = cid_dish;
}

RERestDish::~RERestDish()
{
    delete ui;
}

bool RERestDish::openEditor(int dishId, QWidget *parent)
{
    if (dishId <= 0) {
        return false;
    }
    QMap<QString, QVariant> bind;
    bind[":f_id"] = dishId;
    DatabaseResult dr;
    Database db;
    const Db dbInfo = Base::fPreferences.getDatabase(Base::fDbName);
    db.setConnectionParams(dbInfo.dc_main_host, dbInfo.dc_main_path, dbInfo.dc_main_user, dbInfo.dc_main_pass);
    if (!db.open()) {
        message_error(db.fLastError);
        return false;
    }
    const QString sql = QString(
                            "select d.f_id, p.f_%1 as f_partname, d.f_defstore, st.f_name as f_defstorename, "
                            "d.f_type, t.f_%1 as f_type_name, d.f_%1 as f_dish_name, d.f_armsoftname, d.f_text_%1 as f_description, "
                            "d.f_bgColor, d.f_textColor, d.f_queue, d.f_adgt, d.f_as, d.f_lastPrice, d.f_unit, u.f_name as f_unitName, "
                            "d.f_minreminder, d.f_taxdebt, d.f_scancode, d.f_needemarks, d.f_enabled, d.f_fixedasset "
                            "from r_dish d "
                            "inner join r_dish_type t on t.f_id=d.f_type "
                            "inner join r_dish_part p on p.f_id=t.f_part "
                            "inner join r_unit u on u.f_id=d.f_unit "
                            "left join r_store st on st.f_id=d.f_defstore "
                            "where d.f_id=:f_id")
                            .arg(def_lang);
    if (!dr.select(db, sql, bind) || dr.rowCount() == 0) {
        message_error(tr("Dish not found"));
        return false;
    }
    static const int kDishEditorFieldCount = 23;
    if (dr.columnCount() != kDishEditorFieldCount) {
        message_error(tr("Dish not found"));
        return false;
    }
    QList<QVariant> values;
    values.reserve(kDishEditorFieldCount);
    for (int c = 0; c < kDishEditorFieldCount; c++) {
        values << dr.value(0, c);
    }
    RERestDish dlg(values, parent);
    dlg.setValues();
    return dlg.exec() == QDialog::Accepted;
}

void RERestDish::selector(int number, const QVariant &value)
{
    switch(number) {
    case SEL_DISH: {
        CI_Dish *c = value.value<CI_Dish*>();

        if(!c) {
            return;
        }

        addDishRow(c->fCode, c->fName, 0);
        break;
    }

    case SEL_UNIT: {
        CI_Unit *c = value.value<CI_Unit*>();
        dockResponse<CI_Unit, CacheUnit>(ui->leUnitCode, ui->leUnitName, c);
        break;
    }
    }
}

bool RERestDish::isDataCorrect()
{
    if(ui->leTypeCode->asInt() == 0) {
        fDataErrors.append(tr("Type code must be defined"));
    }

    if(ui->leQueue->asInt() == 0) {
        DatabaseResult dr;
        dr.select(fDb, "select max(f_queue) as f_queue from r_dish", fDbBind);
        ui->leQueue->setInt(dr.value("f_queue").toInt() + 1);
    }

    if(ui->leUnitCode->asInt() == 0) {
        fDataErrors << tr("Unit must be defined");
    }

    if(ui->leFiscalDebt->asInt() == 0) {
        fDataErrors << tr("Fiscal department cannot be empty");
    }

    return fDataErrors.count() == 0;
}

void RERestDish::valuesToWidgets()
{
    RowEditorDialog::valuesToWidgets();
    ui->tblRecipe->clearContents();
    ui->tblRecipe->setRowCount(0);

    if(!isNew) {
        fDbBind[":f_dish"] = ui->leCode->asInt();
        fDb.select("select m.f_id, m.f_state, m.f_menu, m.f_price, m.f_print1 "
                   "from r_menu m "
                   "where m.f_dish=:f_dish", fDbBind, fDbRows);
        foreach_rows {
            int row = 0;
            bool found = false;

            for(int i = 0, count = ui->tblMenu->rowCount(); i < count; i++)
            {
                if(cellValue(i, MENU_COL_MENU_ID) == it->at(2).toString()) {
                    row = i;
                    found = true;
                    break;
                }
            }

            if(!found)
            {
                continue;
            }

            setCellValue(row, MENU_COL_REC_ID, it->at(0).toString());
            setCellValue(row, MENU_COL_PRICE, it->at(3).toString());
            setPrinterCombo(row, it->at(4).toString());

            if(it->at(1).toInt() == 1) {
                QCheckBox *check = static_cast<QCheckBox*>(ui->tblMenu->cellWidget(row, MENU_COL_ENABLED));
                check->setChecked(true);
            }
        }
        fDbBind[":f_dish"] = ui->leCode->asInt();
        DatabaseResult dr;
        dr.select("select r.f_part, d.f_en, r.f_qty "
                  "from r_recipe r "
                  "left join r_dish d on d.f_id=r.f_part "
                  "where r.f_dish=:f_dish", fDbBind);

        for(int i = 0; i < dr.rowCount(); i++) {
            addDishRow(dr.value(i, "f_part").toString(), dr.value(i, "f_en").toString(), dr.value(i, "f_qty").toDouble());
        }

        fDbBind[":f_dish"] = ui->leCode->text();
        dr.select(fDb, "select f_code from r_dish_scancode where f_dish=:f_dish", fDbBind);

        for(int  i = 0; i < dr.rowCount(); i++) {
            QListWidgetItem *item = new QListWidgetItem(ui->lstScancodes);
            item->setText(dr.value(i, "f_scancode").toString());
            ui->lstScancodes->addItem(item);
        }
    }

    fDbBind[":f_dish"] = ui->leCode->asInt();
    fDb.select("select m.f_id, m.f_mod, mn.f_" + def_lang + " "
               "from r_dish_mod_required m "
               "inner join r_dish_mod mn on mn.f_id=m.f_mod "
               "where m.f_dish=:f_dish", fDbBind, fDbRows);
    CI_RestDishMod mod;
    foreach_rows {
        mod.fCode = it->at(1).toString();
        mod.fName = it->at(2).toString();
        dishMod(&mod);
        ui->tblModifier->item(ui->tblModifier->rowCount() - 1, 0)->setText(it->at(0).toString());
    }
    CI_Unit *cu = CacheUnit::instance()->get(ui->leUnitCode->text());
    dockResponse<CI_Unit, CacheUnit>(ui->leUnitCode, ui->leUnitName, cu);
    DatabaseResult dr;
    fDbBind[":f_id"] = ui->leCode->asInt();
    dr.select(fDb, "select f_tax, f_defstore from r_dish where f_id=:f_id", fDbBind);
    ui->chAutoPrintTax->setChecked(dr.value("f_tax").toBool());
    ui->leDefStore->setText(dr.value("f_defstore").toString());
    dockResponse<CI_RestStore, CacheRestStore>(ui->leDefStore, ui->leDefStoreName, 0);
    fTrackControl->resetChanges();
}

void RERestDish::clearWidgets()
{
    RowEditorDialog::clearWidgets();

    for(int i = 0, count = ui->tblMenu->rowCount(); i < count; i++) {
        QCheckBox *check = static_cast<QCheckBox*>(ui->tblMenu->cellWidget(i, MENU_COL_ENABLED));
        check->setChecked(false);
        setCellValue(i, MENU_COL_REC_ID, "");
        setCellValue(i, MENU_COL_PRICE, "");
        setPrinterCombo(i, QString());
    }

    ui->tblModifier->clearContents();
    ui->tblModifier->setRowCount(0);
    ui->lstScancodes->clear();
    fImageChanged = false;
    fImageLoaded = false;
    ui->lbImage->setPixmap(QPixmap(":/images/cancel.png"));
}

void RERestDish::save()
{
    ui->leBarcode->setText(ui->leBarcode->text().trimmed());
#ifdef RESORT_AUDIT_LOG
    const int dishIdBefore = ui->leCode->asInt();
    const QString snapshotBefore = dishIdBefore > 0 ? ResortLog::dishSnapshotJson(fDb, dishIdBefore) : QString();
#endif
    RowEditorDialog::save();
    fDbBind[":f_dish"] = ui->leCode->asInt();
    QStringList enabledMenuIds;
    for(int i = 0, rowCount = ui->tblMenu->rowCount(); i < rowCount; i++) {
        enabledMenuIds << cellValue(i, MENU_COL_MENU_ID);
    }
    if(!enabledMenuIds.isEmpty()) {
        fDb.select(QString("delete from r_menu where f_dish=:f_dish and f_menu in (%1)")
                       .arg(enabledMenuIds.join(",")),
                   fDbBind, fDbRows);
    }

    for(int i = 0, rowCount = ui->tblMenu->rowCount(); i < rowCount; i++) {
        QCheckBox *check = static_cast<QCheckBox*>(ui->tblMenu->cellWidget(i, MENU_COL_ENABLED));
        fDbBind[":f_state"] = static_cast<int>(check->isChecked());
        fDbBind[":f_menu"] = cellValue(i, MENU_COL_MENU_ID);
        fDbBind[":f_dish"] = ui->leCode->text();
        fDbBind[":f_price"] = QLocale().toFloat(cellValue(i, MENU_COL_PRICE));
        EQComboBox *print1 = printerCombo(i);
        fDbBind[":f_print1"] = print1 ? print1->currentText().trimmed() : QString();
        fDbBind[":f_print2"] = QString();
        fDbBind[":f_store"] = 0;
        fDbBind[":f_complex"] = 0;
        fDb.insert("r_menu", fDbBind);
    }

    for(QStringList::const_iterator it = fRemovedModifiers.begin(); it != fRemovedModifiers.end(); it++) {
        fDbBind[":f_id"] = *it;
        fDb.select("delete from r_dish_mod_required where f_id=:f_id", fDbBind, fDbRows);
    }

    for(int i = 0, rowCount = ui->tblModifier->rowCount(); i < rowCount; i++) {
        if(ui->tblModifier->item(i, 0)->text().isEmpty()) {
            fDbBind[":f_dish"] = ui->leCode->asInt();
            fDbBind[":f_mod"] = ui->tblModifier->item(i, 1)->text();
            fDb.insert("r_dish_mod_required", fDbBind);
        }
    }

    if(fImageChanged) {
        QPixmap p = ui->lbImage->pixmap();
        QByteArray bytes;
        QBuffer buff(&bytes);
        buff.open(QIODevice::WriteOnly);
        p.save(&buff, "PNG");
        fDbBind[":f_image"] = bytes;
        fDb.update("r_dish", fDbBind, where_id(ui->leCode->asInt()));
    }

    /* correct queue */
    fDbBind[":f_queue"] = ui->leQueue->asInt();
    fDb.select("update r_dish set f_queue=f_queue+1 where f_queue>=:f_queue", fDbBind, fDbRows);
    fDbBind[":f_queue"] = ui->leQueue->asInt();
    fDb.update("r_dish", fDbBind, where_id(ui->leCode->asInt()));
    /* recipe */
    fDbBind[":f_dish"] = ui->leCode->asInt();
    fDb.select("delete from r_recipe where f_dish=:f_dish", fDbBind, fDbRows);

    for(int i = 0; i < ui->tblRecipe->rowCount(); i++) {
        fDbBind[":f_dish"] = ui->leCode->asInt();
        fDbBind[":f_part"] = ui->tblRecipe->toInt(i, 0);
        fDbBind[":f_qty"] = ui->tblRecipe->lineEdit(i, 2)->asDouble();
        fDb.insert("r_recipe", fDbBind);
    }

    fDbBind[":f_lastPrice"] = ui->leLastPrice->asDouble();
    fDbBind[":f_unit"] = ui->leUnitCode->text();
    fDb.update("r_dish", fDbBind, where_id(ui->leCode->asInt()));
    /* scancodes */
    fDbBind[":f_dish"] = ui->leCode->text();
    fDb.select("delete from r_dish_scancode where f_dish=:f_dish", fDbBind, fDbRows);

    for(int i = 0; i < ui->lstScancodes->count(); i++) {
        fDbBind[":f_code"] = ui->lstScancodes->item(i)->text();
        fDb.select("delete from r_dish_scancode where f_code=:f_code", fDbBind, fDbRows);
        fDbBind[":f_dish"] = ui->leCode->text();
        fDbBind[":f_code"] = ui->lstScancodes->item(i)->text();
        fDb.insert("r_dish_scancode", fDbBind);
    }

    fDbBind[":f_tax"] = ui->chAutoPrintTax->isChecked();
    fDbBind[":f_defstore"] = ui->leDefStore->asInt();
    fDb.update("r_dish", fDbBind, where_id(ui->leCode->asInt()));

#ifdef RESORT_AUDIT_LOG
    const int dishIdAfter = ui->leCode->asInt();
    if(dishIdAfter > 0) {
        const QString snapshotAfter = ResortLog::dishSnapshotJson(fDb, dishIdAfter);
        if(dishIdBefore > 0) {
            if(snapshotBefore != snapshotAfter) {
                ResortLog::logSnapshot(QStringLiteral("dish"), QString::number(dishIdAfter),
                                       QStringLiteral("dish_save"), snapshotBefore, snapshotAfter);
            }
        } else {
            ResortLog::logSnapshot(QStringLiteral("dish"), QString::number(dishIdAfter),
                                   QStringLiteral("dish_create"), QString(), snapshotAfter);
        }
    }
#endif
}

void RERestDish::hide()
{
    if(ui->tabPage->currentIndex() == 2) {
        ui->tabPage->setCurrentIndex(0);
    }
}

void RERestDish::returnCtrlPressed()
{
    on_btnOk_clicked();
}

void RERestDish::tabPageIndexChanged(int index)
{
    if(index == 3) {
        if(!fImageLoaded) {
            if(ui->leCode->asInt() > 0) {
                fDbBind[":f_id"] = ui->leCode->asInt();
                fDb.select("select f_image from r_dish where f_id=:f_id", fDbBind, fDbRows);
                QPixmap p;
                p.loadFromData(fDbRows.at(0).at(0).toByteArray());
                int w = ui->lbImage->width();
                int h = ui->lbImage->height();
                ui->lbImage->setPixmap(p.scaled(w, h));
            }
        }
    }
}

void RERestDish::store2(CI_RestStore *s)
{
    dockResponse<CI_RestStore, CacheRestStore>(ui->leDefStore, ui->leDefStoreName, s);
}

void RERestDish::dishMod(CI_RestDishMod *m)
{
    if(m) {
        int row = ui->tblModifier->rowCount();
        ui->tblModifier->setRowCount(row + 1);

        for(int i = 0, colCount = ui->tblModifier->columnCount(); i < colCount; i++) {
            ui->tblModifier->setItem(row, i, new QTableWidgetItem());
        }

        ui->tblModifier->item(row, 1)->setText(m->fCode);
        ui->tblModifier->item(row, 2)->setText(m->fName);
        EPushButton *b = new EPushButton(this);
        b->setMinimumSize(25, 25);
        b->setMaximumSize(25, 25);
        b->setIcon(QIcon(":/images/garbage.png"));
        b->setTag(row);
        connect(b, SIGNAL(clickedWithTag(int)), this, SLOT(btnRemoveModifier(int)));
        ui->tblModifier->setCellWidget(row, 3, b);
    }
}

void RERestDish::dishType(CI_RestDishType *c)
{
    dockResponse<CI_RestDishType, CacheRestDishType>(ui->leTypeCode, ui->leTypeName, c);
}

void RERestDish::btnRemoveModifier(int row)
{
    fRemovedModifiers.append(ui->tblModifier->item(row, 0)->text());
    ui->tblModifier->removeRow(row);
    for(int i = 0; i < ui->tblModifier->rowCount(); i++) {
        EPushButton *b = qobject_cast<EPushButton *>(ui->tblModifier->cellWidget(i, 3));
        if(b) {
            b->setTag(i);
        }
    }
}

void RERestDish::on_btnTextColor_clicked()
{
    QColor color = QColorDialog::getColor(ui->leTextColor->color(), this, tr("Background color"));
    ui->leTextColor->setText(QString::number((int)color.rgb()));
}

void RERestDish::on_btnBgColor_clicked()
{
    QColor color = QColorDialog::getColor(ui->leBgColor->color(), this, tr("Background color"));
    ui->leBgColor->setText(QString::number((int)color.rgb()));
}

void RERestDish::on_btnCancel_clicked()
{
    reject();
}

void RERestDish::on_btnOk_clicked()
{
    if(ui->leMinReminder->isEmpty()) {
        ui->leMinReminder->setText("0");
    }

    if(!isDataCorrect()) {
        message_error(fDataErrors.join("<br>"));
        fDataErrors.clear();
        return;
    }

    save();
}

EQComboBox *RERestDish::createPrinterCombo(int row, const QString &menuName)
{
    EQComboBox *cb = new EQComboBox(this);
    cb->fRow = row;
    cb->addItem(QString());
    for(const QString &name : fPrinterNames) {
        cb->addItem(name);
    }
    ui->tblMenu->setCellWidget(row, MENU_COL_PRINT1, cb);
    fTrackControl->addWidget(cb, "Printer1 for " + menuName);
    return cb;
}

EQComboBox *RERestDish::printerCombo(int row) const
{
    return qobject_cast<EQComboBox *>(ui->tblMenu->cellWidget(row, MENU_COL_PRINT1));
}

void RERestDish::setPrinterCombo(int row, const QString &printerName)
{
    EQComboBox *cb = printerCombo(row);
    if(!cb) {
        return;
    }
    const int idx = printerName.isEmpty() ? 0 : cb->findText(printerName);
    cb->setCurrentIndex(idx >= 0 ? idx : 0);
}

EQLineEdit* RERestDish::createLineEdit(int row, int column)
{
    EQLineEdit *le = new EQLineEdit(this);
    le->setReadOnly(false);
    le->fRow = row;
    le->fColumn = column;
    le->setFrame(false);

    if(column == MENU_COL_PRICE) {
        le->setValidator(new QDoubleValidator());
    }

    ui->tblMenu->setCellWidget(row, column, le);
    return le;
}

QString RERestDish::cellValue(int row, int column)
{
    EQLineEdit *l = static_cast<EQLineEdit*>(ui->tblMenu->cellWidget(row, column));
    return l->text();
}

void RERestDish::setCellValue(int row, int column, const QString &value)
{
    EQLineEdit *l = static_cast<EQLineEdit*>(ui->tblMenu->cellWidget(row, column));
    l->setText(value);
}

void RERestDish::addDishRow(const QString &code, const QString &name, double qty)
{
    int row = ui->tblRecipe->rowCount();
    ui->tblRecipe->setRowCount(row + 1);
    ui->tblRecipe->setItemWithValue(row, 0, code);
    ui->tblRecipe->setItemWithValue(row, 1, name);
    EQLineEdit *l = ui->tblRecipe->addLineEdit(row, 2, false);
    l->setValidator(new QDoubleValidator(0, 10000, 3));
    l->setDouble(qty);
}

void RERestDish::on_btnAddModifier_clicked()
{
    bool ok = false;
    const QString name = QInputDialog::getText(this, tr("Optional modifiers"), tr("Name"),
                                               QLineEdit::Normal, QString(), &ok).trimmed();
    if(!ok || name.isEmpty()) {
        return;
    }

    for(int i = 0; i < ui->tblModifier->rowCount(); i++) {
        if(ui->tblModifier->item(i, 2)
                && ui->tblModifier->item(i, 2)->text().compare(name, Qt::CaseInsensitive) == 0) {
            return;
        }
    }

    QString modId;
    fDbBind[":f_am"] = name;
    fDbBind[":f_en"] = name;
    fDbBind[":f_ru"] = name;
    fDb.select("select f_id from r_dish_mod where f_am=:f_am or f_en=:f_en or f_ru=:f_ru",
               fDbBind, fDbRows);
    if(fDbRows.count() > 0) {
        modId = fDbRows.at(0).at(0).toString();
    } else {
        fDbBind[":f_am"] = name;
        fDbBind[":f_en"] = name;
        fDbBind[":f_ru"] = name;
        modId = QString::number(fDb.insert("r_dish_mod", fDbBind));
        CacheRestDishMod::instance()->clear();
        CacheRestDishMod::instance()->load();
    }

    CI_RestDishMod mod;
    mod.fCode = modId;
    mod.fName = name;
    dishMod(&mod);
}

void RERestDish::on_btnCopyModifiers_clicked()
{
    fModifiersClipboard.clear();
    for(int i = 0; i < ui->tblModifier->rowCount(); i++) {
        QTableWidgetItem *codeItem = ui->tblModifier->item(i, 1);
        QTableWidgetItem *nameItem = ui->tblModifier->item(i, 2);
        if(!codeItem || !nameItem || codeItem->text().isEmpty()) {
            continue;
        }
        fModifiersClipboard.append(qMakePair(codeItem->text(), nameItem->text()));
    }
}

void RERestDish::on_btnPasteModifiers_clicked()
{
    if(fModifiersClipboard.isEmpty()) {
        return;
    }

    for(const QPair<QString, QString> &entry : fModifiersClipboard) {
        bool exists = false;
        for(int i = 0; i < ui->tblModifier->rowCount(); i++) {
            QTableWidgetItem *codeItem = ui->tblModifier->item(i, 1);
            if(codeItem && codeItem->text() == entry.first) {
                exists = true;
                break;
            }
        }
        if(exists) {
            continue;
        }
        CI_RestDishMod mod;
        mod.fCode = entry.first;
        mod.fName = entry.second;
        dishMod(&mod);
    }
}

void RERestDish::on_btnLoadImage_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this, tr("Select image"), "", "*.jpg;*.png;*.jpeg");

    if(!fileName.isEmpty()) {
        fImageChanged = true;
        int w = ui->lbImage->width();
        int h = ui->lbImage->height();
        QPixmap p(fileName);
        ui->lbImage->setPixmap(p.scaled(w, h));
    }
}

void RERestDish::on_btnAppendRecipe_clicked()
{
    fDockDish->show();
}

void RERestDish::on_btnRemoveRecipeRow_clicked()
{
    int row = ui->tblRecipe->currentRow();

    if(row < 0) {
        return;
    }

    if(message_confirm_tr("Confirm to delete selected row") != QDialog::Accepted) {
        return;
    }

    ui->tblRecipe->removeRow(row);
}

void RERestDish::on_btnClearRecipe_clicked()
{
    if(message_confirm_tr("Confirm to clear recipe") != QDialog::Accepted) {
        return;
    }

    ui->tblRecipe->clearContents();
    ui->tblRecipe->setRowCount(0);
}

void RERestDish::on_chContainItself_clicked(bool checked)
{
    for(int i = 0; i < ui->tblRecipe->rowCount(); i++) {
        if(ui->tblRecipe->toString(i, 0) == ui->leCode->text()) {
            if(checked) {
                return;
            } else {
                ui->tblRecipe->removeRow(i);
                return;
            }
        }
    }

    CI_Dish *c = CacheDish::instance()->get(ui->leCode->text());

    if(!c) {
        CacheDish::instance()->load();
        c = CacheDish::instance()->get(ui->leCode->text());
    }

    if(!c) {
        message_error(tr("Please refresh data"));
        return;
    }

    addDishRow(c->fCode, c->fName, 1);
}

void RERestDish::on_btnTrack_clicked()
{
    DlgTracking::showTracking(TRACK_DISH, ui->leCode->text());
}

void RERestDish::on_leReadScancode_returnPressed()
{
    if(ui->leReadScancode->isEmpty()) {
        return;
    }

    QListWidgetItem *item = new QListWidgetItem(ui->lstScancodes);
    item->setText(ui->leReadScancode->text());
    ui->lstScancodes->addItem(item);
    ui->leReadScancode->clear();
}

void RERestDish::on_btnRemove_clicked()
{
    QString err;
    fDbBind[":f_material"] = ui->leCode->asInt();
    DatabaseResult dr;
    dr.select("select * from r_body where f_material=:f_material", fDbBind);

    if(dr.rowCount() > 0) {
        err += tr("This code used in store") + "<BR>";
    }

    fDbBind[":f_dish"] = ui->leCode->asInt();
    dr.select("select * from o_dish where f_dish=:f_dish", fDbBind);

    if(dr.rowCount() > 0) {
        err += tr("This code used in sales") + "<BR>";
    }

    fDbBind[":f_goods"] = ui->leCode->asInt();
    dr.select("select * from st_body where f_goods=:f_goods", fDbBind);

    if(dr.rowCount() > 0) {
        err += tr("Այս կոդը օգտագործվել է պահեստի գույքագրման մեջ") + "<BR>";
    }

    fDbBind[":f_goods"] = ui->leCode->asInt();
    dr.select("select * from r_inventorization_qty where f_goods=:f_goods", fDbBind);

    if(dr.rowCount() > 0) {
        err += tr("Այս կոդը օգտագործվել է պահեստի գույքագրման մեջ") + "<BR>";
    }

    if(!err.isEmpty()) {
        message_error(err);
        return;
    }

    if(message_confirm(tr("Confirm to remove")) != QDialog::Accepted) {
        return;
    }

    fDbBind[":f_id"] = ui->leCode->asInt();
    dr.select("delete from r_recipe where f_dish=:f_id or f_part=:f_id", fDbBind);
    fDbBind[":f_id"] = ui->leCode->asInt();
    dr.select("delete from r_dish where f_id=:f_id", fDbBind);
    message_info(tr("Deleted"));
    reject();
}
