#include "rerestdishcomment.h"
#include "ui_rerestdishcomment.h"
#include "message.h"
#include "wreportgrid.h"

RERestDishComment::RERestDishComment(QList<QVariant> &values, QWidget *parent) :
    RowEditorDialog(values, TRACK_DISH_COMMENT, parent),
    ui(new Ui::RERestDishComment)
{
    ui->setupUi(this);
    addWidget(ui->leCode, "Code");
    addWidget(ui->leNameAm, "Name, am");
    addWidget(ui->leNameEn, "Name, en");
    addWidget(ui->leNameRu, "Name, ru");
    fTable = "r_dish_comment";
}

RERestDishComment::~RERestDishComment()
{
    delete ui;
}

void RERestDishComment::setValues()
{
    RowEditorDialog::setValues();
    ui->btnDelete->setEnabled(ui->leCode->asInt() > 0);
}

bool RERestDishComment::isDataCorrect()
{
    if (ui->leNameAm->text().trimmed().isEmpty()
            && ui->leNameEn->text().trimmed().isEmpty()
            && ui->leNameRu->text().trimmed().isEmpty()) {
        fDataErrors << tr("Name is required");
        return false;
    }
    return true;
}

void RERestDishComment::on_btnCancel_clicked()
{
    reject();
}

void RERestDishComment::on_btnOk_clicked()
{
    save();
}

void RERestDishComment::on_btnDelete_clicked()
{
    if (ui->leCode->asInt() == 0) {
        return;
    }
    if (message_confirm(tr("Confirm to remove")) != QDialog::Accepted) {
        return;
    }
    fDbBind[":f_id"] = ui->leCode->asInt();
    fDb.select("delete from r_dish_comment where f_id=:f_id", fDbBind, fDbRows);
    WReportGrid *grid = qobject_cast<WReportGrid *>(parentWidget());
    reject();
    if (grid) {
        grid->on_btnRefresh_clicked();
    }
}
