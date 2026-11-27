#ifndef DLGASEXPORTDISHACCOUNTS_H
#define DLGASEXPORTDISHACCOUNTS_H

#include <QDialog>
#include "asexportconstants.h"

class QTableWidgetItem;

namespace Ui {
class DlgAsExportDishAccounts;
}

class DlgAsExportDishAccounts : public QDialog
{
    Q_OBJECT

public:
    explicit DlgAsExportDishAccounts(const AsExportConstants &common, QWidget *parent = nullptr);
    ~DlgAsExportDishAccounts();

private slots:
    void on_btnCancel_clicked();
    void on_btnOk_clicked();
    void on_leFilter_textChanged(const QString &text);
    void on_tbl_itemChanged(QTableWidgetItem *item);

private:
    Ui::DlgAsExportDishAccounts *ui;
    bool fLoaded;
    void loadDishes();
    void applyFilter(const QString &text);
    void setReadOnlyItem(int row, int column, const QString &text);
    void setEditableItem(int row, int column, const QString &text);
    static void paintOverride(QTableWidgetItem *item);
};

#endif // DLGASEXPORTDISHACCOUNTS_H
