#ifndef DLGSTOREINPUTDOC_H
#define DLGSTOREINPUTDOC_H

#include "baseextendeddialog.h"
#include <QDate>

namespace Ui
{
class DlgStoreInputDoc;
}

struct StoreInputLine {
    int bodyId = 0;
    int materialId = 0;
    QString name;
    double qty = 0;
    double price = 0;
};

class DlgStoreInputDoc : public BaseExtendedDialog
{
    Q_OBJECT

public:
    explicit DlgStoreInputDoc(QWidget *parent = nullptr);
    ~DlgStoreInputDoc();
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
    Ui::DlgStoreInputDoc *ui;
    int fDocId = 0;
    int fStoreId = 0;
    int fState = 0;
    QDate fDate;
    QString fStoreName;
    QString fInvoice;
    QString fComment;
    QList<StoreInputLine> fLines;
    bool fReadOnly = false;

    void applyReadOnly();
    void refreshHeader();
    void refreshTable();
    void recountTotal();
    bool loadDoc(int docId);
    bool saveDraft();
    bool findMaterialByCode(const QString &rawCode, int &materialId, QString &name, double &price);
    QString extractBarcode(const QString &code) const;
    void addOrUpdateLine(int materialId, const QString &name, double qty, double price);
    void focusScan();
};

#endif // DLGSTOREINPUTDOC_H
