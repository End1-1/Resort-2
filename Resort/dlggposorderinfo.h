#ifndef DLGGPOSORDERINFO_H
#define DLGGPOSORDERINFO_H

#include "baseextendeddialog.h"

namespace Ui
{
class DlgGPOSOrderInfo;
}

class DlgGPOSOrderInfo : public BaseExtendedDialog
{
    Q_OBJECT

public:
    explicit DlgGPOSOrderInfo(QWidget *parent = 0);
    ~DlgGPOSOrderInfo();
    void setOrder(const QString &id);
    void setVaucher(const QString &id);
    void setReadOnly(bool readOnly);
private slots:
    void showDishHistory(int tag);
    void deleteDishRow(int row);
    void replaceDishRow(int row);
    void on_btnOk_clicked();
    void on_btnSave_clicked();
    void on_tblData_currentItemChanged(QTableWidgetItem *current, QTableWidgetItem *previous);
    void on_btnPrint_clicked();
    void on_btnTracking_clicked();
    void on_btnSetFiscalNumber_clicked();
    void on_tblFiscal_cellDoubleClicked(int row, int column);

private:
    Ui::DlgGPOSOrderInfo* ui;
    bool fReadOnly = false;
    void countTotal();
    void addRowButtons();
    void updateOrderTotal();
    void recalculateStoreForOrder();
    int storeForDish(int dishId, int orderId);
    void loadFiscalLog(const QString &orderId);
    void loadCardInfo(const QString &orderId);
    void loadTalonInfo(const QString &orderId);
    void clearCardInfo();
    void clearTalonInfo();
    void setExtraTabVisible(QWidget *tab, bool visible);
    static QString decodeFiscalIn(const QString &raw);
};

#endif // DLGGPOSORDERINFO_H
