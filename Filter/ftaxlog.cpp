#include "ftaxlog.h"
#include "ui_ftaxlog.h"
#include "wreportgrid.h"
#include "dlggetidname.h"
#include "defines.h"

#include <QDialog>
#include <QDialogButtonBox>
#include <QTextEdit>
#include <QVBoxLayout>

FTaxLog::FTaxLog(QWidget *parent) :
    WFilterBase(parent),
    ui(new Ui::FTaxLog)
{
    ui->setupUi(this);
    fReportGrid->setupTabTextAndIcon(tr("HDM log"), ":/images/tax.png");
    ui->deStart->setDate(QDate::currentDate());
    ui->deEnd->setDate(QDate::currentDate());
    ui->teStart->setTime(QTime(0, 0, 0));
    ui->teEnd->setTime(QTime(23, 59, 59));
    connect(ui->leBranch, &EQLineEdit::customButtonClicked, this, &FTaxLog::branchEditDoubleClick);
    connect(fReportGrid, SIGNAL(doubleClickOnRow(QList<QVariant>)), this, SLOT(doubleClickOnRow(QList<QVariant>)));
}

FTaxLog::~FTaxLog()
{
    delete ui;
}

QString FTaxLog::reportTitle()
{
    return tr("HDM log %1 %2 - %3 %4")
            .arg(ui->deStart->date().toString(def_date_format))
            .arg(ui->teStart->time().toString(def_time_format))
            .arg(ui->deEnd->date().toString(def_date_format))
            .arg(ui->teEnd->time().toString(def_time_format));
}

QWidget *FTaxLog::firstElement()
{
    return ui->deStart;
}

void FTaxLog::apply(WReportGrid *rg)
{
    rg->fModel->clearColumns();
    rg->fModel->setColumn(140, "", tr("Date/time"))
            .setColumn(120, "", tr("Branch"))
            .setColumn(80, "", tr("Order"))
            .setColumn(100, "", tr("Fiscal"))
            .setColumn(300, "", tr("Request"))
            .setColumn(300, "", tr("Response"))
            .setColumn(250, "", tr("Error"));

    const QString jsonIn = QStringLiteral(
                "case "
                "when tl.f_in is null or tl.f_in='' then '' "
                "when left(tl.f_in, 1)='{' then tl.f_in "
                "else cast(from_base64(tl.f_in) as char character set utf8mb4) "
                "end");

    const QString dtFrom = QStringLiteral("%1 %2")
            .arg(ui->deStart->date().toString(def_mysql_date_format))
            .arg(ui->teStart->time().toString(QStringLiteral("HH:mm:ss")));
    const QString dtTo = QStringLiteral("%1 %2")
            .arg(ui->deEnd->date().toString(def_mysql_date_format))
            .arg(ui->teEnd->time().toString(QStringLiteral("HH:mm:ss")));

    QString where = QStringLiteral("where tl.f_time between '%1' and '%2' ")
            .arg(dtFrom, dtTo);

    if(!ui->leBranch->fHiddenText.isEmpty()) {
        where += QStringLiteral(" and h.f_branch in (%1) ").arg(ui->leBranch->fHiddenText);
    }

    const QString query = QStringLiteral(
                "select tl.f_time, "
                "coalesce(br.f_name, ''), "
                "tl.f_order, "
                "tl.f_fiscal, "
                "%1 as f_request, "
                "tl.f_out, "
                "tl.f_err "
                "from o_tax_log tl "
                "left join o_header h on h.f_id=tl.f_order "
                "left join r_branch br on br.f_id=h.f_branch ")
            .arg(jsonIn)
            + where
            + QStringLiteral(" order by tl.f_time desc, tl.f_id desc");

    rg->fModel->setSqlQuery(query);
    rg->fModel->apply(rg);
    rg->fTableView->resizeColumnsToContents();
}

void FTaxLog::branchEditDoubleClick(bool v)
{
    Q_UNUSED(v)
    QString id, name;

    if(DlgGetIDName::get(id, name, idname_branch, this)) {
        ui->leBranch->setText(name);
        ui->leBranch->fHiddenText = id;
        apply(fReportGrid);
    }
}

void FTaxLog::doubleClickOnRow(const QList<QVariant> &row)
{
    if(row.count() < 7) {
        return;
    }

    QString text;
    text += tr("Date/time") + QStringLiteral(": ") + row.at(0).toString() + QStringLiteral("\n");
    text += tr("Branch") + QStringLiteral(": ") + row.at(1).toString() + QStringLiteral("\n");
    text += tr("Order") + QStringLiteral(": ") + row.at(2).toString() + QStringLiteral("\n");
    text += tr("Fiscal") + QStringLiteral(": ") + row.at(3).toString() + QStringLiteral("\n\n");

    const QString request = row.at(4).toString();
    const QString response = row.at(5).toString();
    const QString error = row.at(6).toString();

    text += tr("Request") + QStringLiteral(":\n") + request + QStringLiteral("\n\n");
    text += tr("Response") + QStringLiteral(":\n") + response + QStringLiteral("\n\n");

    if(!error.isEmpty()) {
        text += tr("Error") + QStringLiteral(":\n") + error;
    }

    QDialog dlg(fReportGrid);
    dlg.setWindowTitle(tr("HDM log entry"));
    dlg.resize(900, 600);
    auto *layout = new QVBoxLayout(&dlg);
    auto *editor = new QTextEdit(&dlg);
    editor->setReadOnly(true);
    editor->setPlainText(text);
    layout->addWidget(editor);
    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Close, &dlg);
    connect(buttons, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
    layout->addWidget(buttons);
    dlg.exec();
}
