#ifndef DLGINVENTORYINPUTDOC_H
#define DLGINVENTORYINPUTDOC_H

#include "baseextendeddialog.h"
#include <QDate>

namespace Ui
{
class DlgInventoryInputDoc;
}

struct InventoryInputLine {
    int bodyId = 0;
    int goodsId = 0;
    QString name;
    double qty = 0;
    double price = 0;
};

class DlgInventoryInputDoc : public BaseExtendedDialog
{
    Q_OBJECT

public:
    explicit DlgInventoryInputDoc(QWidget *parent = nullptr);
    ~DlgInventoryInputDoc();
    void prepareToShow();
    static bool showDialog(QWidget *parent, int storeId, const QString &storeName,
                           const QDate &date, int docId = 0);

private slots:
    void on_leScan_returnPressed();
    void on_btnInvoice_clicked();
    void on_btnComment_clicked();
    void on_btnRemove_clicked();
    void on_btnSave_clicked();
    void on_btnBack_clicked();
    void on_tblGoods_cellClicked(int row, int column);

private:
    Ui::DlgInventoryInputDoc *ui;
    int fDocId = 0;
    int fStoreId = 0;
    int fState = 0;
    QDate fDate;
    QString fStoreName;
    QString fInvoice;
    QString fComment;
    QList<InventoryInputLine> fLines;
    bool fReadOnly = false;

    void applyReadOnly();
    void refreshHeader();
    void refreshTable();
    void recountTotal();
    bool loadDoc(int docId);
    bool saveDraft();
    bool findGoodsByCode(const QString &rawCode, int &goodsId, QString &name, double &price);
    QString extractBarcode(const QString &code) const;
    void addOrUpdateLine(int goodsId, const QString &name, double qty, double price);
    void focusScan();
};

#endif // DLGINVENTORYINPUTDOC_H
