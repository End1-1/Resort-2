#ifndef DLGSHOWSTORAGE_H
#define DLGSHOWSTORAGE_H

#include "baseextendeddialog.h"

namespace Ui
{
class DlgShowStorage;
}

class DlgShowStorage : public BaseExtendedDialog
{
    Q_OBJECT

public:
    explicit DlgShowStorage(QWidget *parent = nullptr);
    ~DlgShowStorage();
    void prepareToShow();
    static void showDialog(QWidget *parent = nullptr);

private slots:
    void on_btnStore_clicked();
    void on_btnRefresh_clicked();
    void on_btnClose_clicked();

private:
    Ui::DlgShowStorage *ui;
    int fStoreId = 0;
    QString fStoreName;

    QString branchStoresSql() const;
    bool ensureStoreSelected();
    void refreshList();
    void applyFilter(const QString &text);
};

#endif // DLGSHOWSTORAGE_H
