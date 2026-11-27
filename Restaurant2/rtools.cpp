#include "rtools.h"
#include "ui_rtools.h"
#include "rdesk.h"
#include "rmessage.h"
#include "session.h"
#include "dlgpaydebt.h"
#include "dlgstoreinput.h"
#include "dlginventoryinput.h"
#include "dlgbreakageinput.h"
#include "dlgshowstorage.h"

RTools::RTools(QWidget *parent) :
    BaseExtendedDialog(parent),
    ui(new Ui::RTools)
{
    ui->setupUi(this);
    fDesk = static_cast<RDesk*>(parent);
    //ui->btnComplex->setEnabled(!fDesk->fDishComplex && fDesk->countTotal() < 0.1);
}

void RTools::setNoTable()
{
    ui->btnOrderComment->setEnabled(false);
    ui->btnShowHideRemovedItems->setEnabled(false);
}

RTools::~RTools()
{
    delete ui;
}

void RTools::on_btnExit_clicked()
{
    reject();
}

void RTools::on_btnShowHideRemovedItems_clicked()
{
    accept();
    fDesk->showHideRemovedItems();
}

void RTools::on_btnOrderComment_clicked()
{
    accept();
    fDesk->setOrderComment();
}

void RTools::on_btnShowNyTotal_clicked()
{
    accept();
    fDesk->showMyTotal();
}

void RTools::on_btnInitCash_clicked()
{
    accept();
    fDesk->initialCash();
}

void RTools::on_btnTotalReport_clicked()
{
    accept();
    fDesk->printTotalToday();
}

void RTools::on_btnTotalYesterday_clicked()
{
    accept();
    fDesk->printTotalYesterday();
}

void RTools::on_btnTotalReportAnyDay_clicked()
{
    accept();
    fDesk->printTotalAnyDay();
}

void RTools::on_btnPrintAnyReport_clicked()
{
    accept();
    fDesk->printReceiptByNumber();
}

void RTools::on_btnPrintVoid_clicked()
{
    accept();
    fDesk->printVoidReport();
}

void RTools::on_btnCloseDay_clicked()
{
    accept();
    fDesk->closeDay();
}

void RTools::on_btnSalary_clicked()
{
    accept();
    fDesk->salary();
}

void RTools::on_btnTotalShort_clicked()
{
    accept();
    fDesk->printTotalShort();
}

void RTools::on_btnCardStat_clicked()
{
    accept();
    fDesk->cardStat();
}

void RTools::on_btnVisitStat_clicked()
{
    accept();
    fDesk->visitStat();
}

void RTools::on_btnCheckCard_clicked()
{
    accept();
    fDesk->checkCardAmount();
}

void RTools::on_btnPrintDailySales_clicked()
{
    accept();
    fDesk->saledItem();
}

void RTools::on_btnSalary_2_clicked()
{
    accept();
    fDesk->employesOfDay();
}

void RTools::on_btnFiscalCancel_clicked()
{
    accept();
    fDesk->fiscalCancel();
}

void RTools::on_btnCloseSession_clicked()
{
    if(!message_question(tr("Confirm to close session"))) {
        return;
    }

    accept();
    fDesk->closeSession();
}

void RTools::on_btnPayDebt_clicked()
{
    accept();
    DlgPayDebt::showDialog(fDesk);
}

void RTools::on_btnInventoryInput_clicked()
{
    accept();
    DlgInventoryInput::showDialog(fDesk);
}

void RTools::on_btnStoreInput_clicked()
{
    accept();
    DlgStoreInput::showDialog(fDesk);
}

void RTools::on_btnBreakageInput_clicked()
{
    accept();
    DlgBreakageInput::showDialog(fDesk);
}

void RTools::on_btnShowStorage_clicked()
{
    accept();
    DlgShowStorage::showDialog(fDesk);
}
