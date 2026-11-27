#ifndef DLGSTOREINPUT_H
#define DLGSTOREINPUT_H

#include "baseextendeddialog.h"
#include <QDate>

namespace Ui
{
class DlgStoreInput;
}

class DlgStoreInput : public BaseExtendedDialog
{
    Q_OBJECT

public:
    explicit DlgStoreInput(QWidget *parent = nullptr);
    ~DlgStoreInput();
    void prepareToShow();
    static void showDialog(QWidget *parent = nullptr);

private slots:
    void on_btnDate_clicked();
    void on_btnStore_clicked();
    void on_btnRefresh_clicked();
    void on_btnNew_clicked();
    void on_btnOpen_clicked();
    void on_btnClose_clicked();
    void on_tblDocs_cellDoubleClicked(int row, int column);

private:
    Ui::DlgStoreInput *ui;
    QDate fDate;
    int fStoreId = 0;
    QString fStoreName;

    QString branchStoresSql() const;
    bool ensureStoreSelected();
    void refreshList();
    void openDoc(int docId);
    int selectedDocId() const;
};

#endif // DLGSTOREINPUT_H
