#ifndef RERESTDISHCOMMENT_H
#define RERESTDISHCOMMENT_H

#include "roweditordialog.h"

namespace Ui {
class RERestDishComment;
}

class RERestDishComment : public RowEditorDialog
{
    Q_OBJECT

public:
    explicit RERestDishComment(QList<QVariant> &values, QWidget *parent = 0);
    ~RERestDishComment();
    virtual void setValues();

protected:
    virtual bool isDataCorrect();

private slots:
    void on_btnCancel_clicked();
    void on_btnOk_clicked();
    void on_btnDelete_clicked();

private:
    Ui::RERestDishComment *ui;
};

#endif // RERESTDISHCOMMENT_H
