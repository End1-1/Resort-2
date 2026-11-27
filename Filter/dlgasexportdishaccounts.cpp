#include "dlgasexportdishaccounts.h"
#include "ui_dlgasexportdishaccounts.h"
#include "database2.h"
#include "message.h"
#include <QBrush>
#include <QColor>
#include <QHeaderView>
#include <QSignalBlocker>
#include <QTableWidgetItem>

namespace {
enum {
    COL_CODE = 0,
    COL_AS,
    COL_NAME,
    COL_BUYER_ACCOUNT,
    COL_PREPAY_ACCOUNT,
    COL_CASHLESS_ACCOUNT,
    COL_VAT_ACCOUNT,
    COL_ECO_TAX,
    COL_EXPENSE_ACCOUNT,
    COL_COUNT
};
}

DlgAsExportDishAccounts::DlgAsExportDishAccounts(const AsExportConstants &common, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DlgAsExportDishAccounts),
    fLoaded(false)
{
    ui->setupUi(this);
    setWindowTitle(tr("Products"));
    ui->leFilter->setPlaceholderText(tr("Filter"));
    ui->lbHint->setText(tr("Empty cells keep the common values.") + "\n"
                        + tr("Buyer account (E)") + ": " + common.buyerAccount + "\n"
                        + tr("Prepayment account (F)") + ": " + common.prepayAccount + "\n"
                        + tr("Cashless account (G)") + ": " + common.cashlessAccount + "\n"
                        + tr("VAT account (L)") + ": " + common.vatAccount + "\n"
                        + tr("Eco tax (W)") + ": " + common.ecoTax + "\n"
                        + tr("Expense account (X)") + ": " + common.expenseAccount);
    ui->tbl->setColumnCount(COL_COUNT);
    ui->tbl->setHorizontalHeaderLabels(QStringList()
                                        << tr("Code")
                                        << tr("ArmSoft")
                                        << tr("Name")
                                        << tr("Buyer account (E)")
                                        << tr("Prepayment account (F)")
                                        << tr("Cashless account (G)")
                                        << tr("VAT account (L)")
                                        << tr("Eco tax (W)")
                                        << tr("Expense account (X)"));
    ui->tbl->setColumnWidth(COL_CODE, 70);
    ui->tbl->setColumnWidth(COL_AS, 100);
    ui->tbl->setColumnWidth(COL_NAME, 400);
    ui->tbl->setColumnWidth(COL_BUYER_ACCOUNT, 150);
    ui->tbl->setColumnWidth(COL_PREPAY_ACCOUNT, 170);
    ui->tbl->setColumnWidth(COL_CASHLESS_ACCOUNT, 160);
    ui->tbl->setColumnWidth(COL_VAT_ACCOUNT, 140);
    ui->tbl->setColumnWidth(COL_ECO_TAX, 110);
    ui->tbl->setColumnWidth(COL_EXPENSE_ACCOUNT, 160);
    ui->tbl->horizontalHeader()->setSectionResizeMode(COL_NAME, QHeaderView::Interactive);
    ui->tbl->horizontalHeader()->setStretchLastSection(false);
    ui->tbl->verticalHeader()->setVisible(false);
    ui->leFilter->setFocus();
    loadDishes();
}

DlgAsExportDishAccounts::~DlgAsExportDishAccounts()
{
    delete ui;
}

void DlgAsExportDishAccounts::loadDishes()
{
    fLoaded = false;

    AsExportDishAccounts accounts;
    accounts.load();

    Database2 db;
    if(!db.open(__dd1Host, __dd1Database, __dd1Username, __dd1Password)) {
        message_error(db.lastDbError());
        return;
    }

    if(!db.exec("SELECT f_id, f_as, f_en FROM r_dish ORDER BY f_en, f_id")) {
        message_error(db.lastDbError());
        return;
    }

    QSignalBlocker blocker(ui->tbl);
    ui->tbl->setRowCount(0);

    int row = 0;
    while(db.next()) {
        const int dishId = db.integer("f_id");
        const AsExportDishAccount account = accounts.items.value(dishId);
        ui->tbl->insertRow(row);
        setReadOnlyItem(row, COL_CODE, QString::number(dishId));
        setReadOnlyItem(row, COL_AS, db.string("f_as"));
        setReadOnlyItem(row, COL_NAME, db.string("f_en"));
        setEditableItem(row, COL_BUYER_ACCOUNT, account.buyerAccount);
        setEditableItem(row, COL_PREPAY_ACCOUNT, account.prepayAccount);
        setEditableItem(row, COL_CASHLESS_ACCOUNT, account.cashlessAccount);
        setEditableItem(row, COL_VAT_ACCOUNT, account.vatAccount);
        setEditableItem(row, COL_ECO_TAX, account.ecoTax);
        setEditableItem(row, COL_EXPENSE_ACCOUNT, account.expenseAccount);
        row++;
    }

    fLoaded = true;
    applyFilter(ui->leFilter->text());
}

void DlgAsExportDishAccounts::setReadOnlyItem(int row, int column, const QString &text)
{
    QTableWidgetItem *item = new QTableWidgetItem(text);
    item->setFlags(item->flags() & ~Qt::ItemIsEditable);
    ui->tbl->setItem(row, column, item);
}

void DlgAsExportDishAccounts::setEditableItem(int row, int column, const QString &text)
{
    QTableWidgetItem *item = new QTableWidgetItem(text);
    paintOverride(item);
    ui->tbl->setItem(row, column, item);
}

void DlgAsExportDishAccounts::paintOverride(QTableWidgetItem *item)
{
    if(item->text().trimmed().isEmpty()) {
        item->setBackground(QBrush());
        item->setToolTip(tr("Common value"));
    } else {
        item->setBackground(QColor(255, 249, 196));
        item->setToolTip(tr("Individual value"));
    }
}

void DlgAsExportDishAccounts::applyFilter(const QString &text)
{
    const QString needle = text.trimmed();

    for(int i = 0; i < ui->tbl->rowCount(); i++) {
        bool match = needle.isEmpty();

        if(!match) {
            for(int c = 0; c < ui->tbl->columnCount(); c++) {
                QTableWidgetItem *item = ui->tbl->item(i, c);
                if(item && item->text().contains(needle, Qt::CaseInsensitive)) {
                    match = true;
                    break;
                }
            }
        }

        ui->tbl->setRowHidden(i, !match);
    }
}

void DlgAsExportDishAccounts::on_leFilter_textChanged(const QString &text)
{
    applyFilter(text);
}

void DlgAsExportDishAccounts::on_tbl_itemChanged(QTableWidgetItem *item)
{
    if(!item) {
        return;
    }

    if(item->column() < COL_BUYER_ACCOUNT) {
        return;
    }

    const QString trimmed = item->text().trimmed();
    if(trimmed != item->text()) {
        item->setText(trimmed);
        return;
    }

    paintOverride(item);
}

void DlgAsExportDishAccounts::on_btnCancel_clicked()
{
    reject();
}

void DlgAsExportDishAccounts::on_btnOk_clicked()
{
    if(!fLoaded) {
        message_error(tr("Product list was not loaded"));
        return;
    }

    AsExportDishAccounts accounts;

    for(int i = 0; i < ui->tbl->rowCount(); i++) {
        QTableWidgetItem *idItem = ui->tbl->item(i, COL_CODE);
        if(!idItem) {
            continue;
        }

        AsExportDishAccount account;
        auto cellText = [this, i](int column) {
            QTableWidgetItem *item = ui->tbl->item(i, column);
            return item ? item->text().trimmed() : QString();
        };
        account.buyerAccount = cellText(COL_BUYER_ACCOUNT);
        account.prepayAccount = cellText(COL_PREPAY_ACCOUNT);
        account.cashlessAccount = cellText(COL_CASHLESS_ACCOUNT);
        account.vatAccount = cellText(COL_VAT_ACCOUNT);
        account.ecoTax = cellText(COL_ECO_TAX);
        account.expenseAccount = cellText(COL_EXPENSE_ACCOUNT);

        if(account.isEmpty()) {
            continue;
        }

        accounts.items.insert(idItem->text().toInt(), account);
    }

    accounts.save();
    accept();
}
