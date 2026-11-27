#ifndef FGIFTCARTFISCAL_H
#define FGIFTCARTFISCAL_H

#include "wfilterbase.h"

namespace Ui {
class FGiftCartFiscal;
}

class FGiftCartFiscal : public WFilterBase
{
    Q_OBJECT

public:
    explicit FGiftCartFiscal(QWidget *parent = nullptr);
    ~FGiftCartFiscal() override;
    QString reportTitle() override;
    QWidget *firstElement() override;
    void apply(WReportGrid *rg) override;

private slots:
    void onRowClicked(int row);
    void expandAll();
    void collapseAll();

private:
    bool isExpenseRow(int row) const;
    void setMark(int row, const QString &mark);
    void applyVisibility(bool expand);

    Ui::FGiftCartFiscal *ui;
};

#endif // FGIFTCARTFISCAL_H
