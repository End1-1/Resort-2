#ifndef DLGBREAKAGEINPUTDOC_H
#define DLGBREAKAGEINPUTDOC_H

#include "baseextendeddialog.h"
#include <QDate>

namespace Ui
{
class DlgBreakageInputDoc;
}

struct BreakageInputLine {
    int bodyId = 0;
    int goodsId = 0;
    QString name;
    double qty = 0;
    double price = 0;
};

class DlgBreakageInputDoc : public BaseExtendedDialog
{
    Q_OBJECT

public:
    explicit DlgBreakageInputDoc(QWidget *parent = nullptr);
    ~DlgBreakageInputDoc();
    void prepareToShow();
    static bool showDialog(QWidget *parent, int storeId, const QString &storeName,
                           const QDate &date, int docId = 0);

private slots:
    void on_leScan_returnPressed();
    void on_btnSearch_clicked();
    void on_btnComment_clicked();
    void on_btnRemove_clicked();
    void on_btnSave_clicked();
    void on_btnBack_clicked();
    void on_tblGoods_cellClicked(int row, int column);

private:
    Ui::DlgBreakageInputDoc *ui;
    int fDocId = 0;
    int fStoreId = 0;
    int fState = 0;
    QDate fDate;
    QString fStoreName;
    QString fComment;
    QList<BreakageInputLine> fLines;
    bool fReadOnly = false;

    void applyReadOnly();
    void refreshHeader();
    void refreshTable();
    void recountTotal();
    bool loadDoc(int docId);
    bool saveDraft();
    bool findFixedAssetByCode(const QString &rawCode, int &goodsId, QString &name, double &price);
    bool loadFixedAsset(int goodsId, QString &name, double &price);
    QString extractBarcode(const QString &code) const;
    QString fixedAssetsSql() const;
    void addOrUpdateLine(int goodsId, const QString &name, double qty, double price);
    void askQtyAndAdd(int goodsId, const QString &name, double price);
    void focusScan();
};

#endif // DLGBREAKAGEINPUTDOC_H
