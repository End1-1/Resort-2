#ifndef FTAXLOG_H
#define FTAXLOG_H

#include "wfilterbase.h"

namespace Ui {
class FTaxLog;
}

class FTaxLog : public WFilterBase
{
    Q_OBJECT

public:
    explicit FTaxLog(QWidget *parent = nullptr);
    ~FTaxLog();
    virtual void apply(WReportGrid *rg) override;
    virtual QWidget *firstElement() override;
    virtual QString reportTitle() override;

private:
    Ui::FTaxLog *ui;

private slots:
    void branchEditDoubleClick(bool v);
    void doubleClickOnRow(const QList<QVariant> &row);
};

#endif // FTAXLOG_H
