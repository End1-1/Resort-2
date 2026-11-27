#include "fgiftcartfiscal.h"
#include "ui_fgiftcartfiscal.h"
#include "tablemodel.h"
#include "wreportgrid.h"
#include <QColor>

namespace {
const int COL_MARK = 0;
const int COL_CODE = 1;
const int COL_AMOUNT = 4;
const int COL_BALANCE = 7;

const char *kSql = R"(
SELECT '' AS f_mark,
       q.col_code,
       q.col_2,
       q.col_3,
       q.col_4,
       q.col_5,
       q.col_6,
       q.col_7
FROM (
    SELECT c.f_code AS sort_code,
           0 AS sort_row,
           CAST(NULL AS DATETIME) AS sort_date,
           0 AS sort_id,
           c.f_code AS col_code,
           RIGHT(c.f_code, 4) AS col_2,
           c.f_info AS col_3,
           c.f_initialamount AS col_4,
           c.f_fiscal AS col_5,
           DATE_FORMAT(t.f_json_time, '%Y-%m-%d %H:%i:%s') AS col_6,
           COALESCE(b.f_balance, 0) AS col_7
    FROM d_gift_cart c
    LEFT JOIN (
        SELECT f_code, SUM(f_amount) AS f_balance
        FROM d_gift_cart_use
        GROUP BY f_code
    ) b ON b.f_code = c.f_code
    LEFT JOIN (
        SELECT h.f_card,
               FROM_UNIXTIME(CAST(JSON_VALUE(tl.f_out, '$.time') AS UNSIGNED) / 1000) AS f_json_time
        FROM (
            SELECT f_id,
                   f_tax,
                   TRIM(SUBSTRING_INDEX(CONCAT(' ', f_paymentModeComment), ' ', -1)) AS f_card
            FROM o_header
            WHERE f_tax > 0
              AND f_tax NOT IN (50000, 100000, 999999999)
              AND f_paymentModeComment <> ''
        ) h
        INNER JOIN o_tax_log tl
            ON tl.f_order = h.f_id
           AND tl.f_fiscal = h.f_tax
           AND CAST(JSON_VALUE(tl.f_out, '$.rseq') AS SIGNED) = h.f_tax
           AND CAST(JSON_VALUE(tl.f_out, '$.rseq') AS SIGNED) > 0
           AND CAST(JSON_VALUE(tl.f_out, '$.rseq') AS SIGNED) NOT IN (50000, 100000, 999999999)
    ) t ON t.f_card = c.f_code
    WHERE c.f_fiscal > 0
      AND c.f_fiscal NOT IN (50000, 100000, 999999999)
      %BALANCE%

    UNION ALL

    SELECT c.f_code,
           1,
           oh.f_dateCash,
           u.f_id,
           NULL,
           CAST(u.f_order AS CHAR),
           DATE_FORMAT(oh.f_dateCash, '%Y-%m-%d %H:%i:%s'),
           ABS(u.f_amount),
           tl.f_fiscal,
           DATE_FORMAT(tl.f_json_time, '%Y-%m-%d %H:%i:%s'),
           tl.f_prepaid
    FROM d_gift_cart c
    INNER JOIN d_gift_cart_use u
        ON u.f_code = c.f_code
       AND u.f_amount < 0
       AND u.f_order > 0
    LEFT JOIN (
        SELECT f_code, SUM(f_amount) AS f_balance
        FROM d_gift_cart_use
        GROUP BY f_code
    ) b ON b.f_code = c.f_code
    LEFT JOIN o_header oh ON oh.f_id = u.f_order
    LEFT JOIN (
        SELECT f_order, f_fiscal, f_json_time, f_prepaid
        FROM (
            SELECT tl.f_order,
                   CAST(JSON_VALUE(tl.f_out, '$.rseq') AS SIGNED) AS f_fiscal,
                   FROM_UNIXTIME(CAST(JSON_VALUE(tl.f_out, '$.time') AS UNSIGNED) / 1000) AS f_json_time,
                   CAST(
                       CASE
                           WHEN LEFT(tl.f_in, 1) = '{'
                               THEN JSON_VALUE(tl.f_in, '$.prePaymentAmount')
                           ELSE JSON_VALUE(
                                    CONVERT(FROM_BASE64(tl.f_in) USING utf8mb4),
                                    '$.prePaymentAmount')
                       END
                   AS DECIMAL(12, 2)) AS f_prepaid,
                   ROW_NUMBER() OVER (
                       PARTITION BY tl.f_order,
                                    CAST(JSON_VALUE(tl.f_out, '$.rseq') AS SIGNED)
                       ORDER BY tl.f_time
                   ) AS rn
            FROM o_tax_log tl
            WHERE CAST(JSON_VALUE(tl.f_out, '$.rseq') AS SIGNED) > 0
              AND CAST(JSON_VALUE(tl.f_out, '$.rseq') AS SIGNED) NOT IN (50000, 100000, 999999999)
        ) z
        WHERE z.rn = 1
    ) tl ON tl.f_order = oh.f_id
        AND tl.f_fiscal = oh.f_tax
        AND oh.f_tax > 0
        AND oh.f_tax NOT IN (50000, 100000, 999999999)
    WHERE c.f_fiscal > 0
      AND c.f_fiscal NOT IN (50000, 100000, 999999999)
      %BALANCE%
) q
ORDER BY q.sort_code, q.sort_row, q.sort_date, q.sort_id
)";
}

FGiftCartFiscal::FGiftCartFiscal(QWidget *parent) :
    WFilterBase(parent),
    ui(new Ui::FGiftCartFiscal)
{
    ui->setupUi(this);
    fReportGrid->setupTabTextAndIcon(QString::fromUtf8("Նվեր քարտի ֆիսկալ"), ":/images/discount.png");
    connect(ui->chWithBalance, &QCheckBox::toggled, this, [this](bool) {
        apply(fReportGrid);
    });
    connect(ui->btnExpand, &QPushButton::clicked, this, &FGiftCartFiscal::expandAll);
    connect(ui->btnCollapse, &QPushButton::clicked, this, &FGiftCartFiscal::collapseAll);
    connect(fReportGrid, &WReportGrid::clickOnRow, this, &FGiftCartFiscal::onRowClicked);
    disconnect(fReportGrid->fTableView->horizontalHeader(), SIGNAL(sectionClicked(int)),
               fReportGrid, SLOT(tblMainHeaderClicked(int)));
    connect(fReportGrid->fModel, &QAbstractItemModel::modelReset, this, [this]() {
        applyVisibility(false);
    }, Qt::QueuedConnection);
}

FGiftCartFiscal::~FGiftCartFiscal()
{
    delete ui;
}

QString FGiftCartFiscal::reportTitle()
{
    return QString::fromUtf8("Նվեր քարտի ֆիսկալ");
}

QWidget *FGiftCartFiscal::firstElement()
{
    return ui->chWithBalance;
}

void FGiftCartFiscal::apply(WReportGrid *rg)
{
    const QString balanceSql = ui->chWithBalance->isChecked()
            ? QStringLiteral(" AND COALESCE(b.f_balance, 0) > 0.001 ")
            : QString();

    rg->fModel->clearColumns();
    rg->fModel->setColumn(28, QString(), QString())
            .setColumn(150, QString(), QString::fromUtf8("Քարտի կոդ"))
            .setColumn(120, QString(), QString::fromUtf8("Համար / պատվեր"))
            .setColumn(260, QString(), QString::fromUtf8("Մեկնաբանություն / ամսաթիվ"))
            .setColumn(140, QString(), QString::fromUtf8("Անվանական / ծախս"))
            .setColumn(90, QString(), QString::fromUtf8("ՀԴՄ"))
            .setColumn(150, QString(), QString::fromUtf8("Կտրոնի ամսաթիվ"))
            .setColumn(160, QString(), QString::fromUtf8("Մնացորդ / կանխավճար"));
    QString sql = QString::fromUtf8(kSql);
    sql.replace(QStringLiteral("%BALANCE%"), balanceSql);
    rg->fModel->setSqlQuery(sql);
    rg->fModel->apply(rg);

    double nominal = 0;
    double balance = 0;
    const int rows = rg->fModel->rowCount();

    for(int row = 0; row < rows; ++row) {
        if(isExpenseRow(row)) {
            continue;
        }

        nominal += rg->fModel->data(row, COL_AMOUNT, Qt::EditRole).toDouble();
        balance += rg->fModel->data(row, COL_BALANCE, Qt::EditRole).toDouble();
    }

    QList<int> cols;
    QList<double> vals;
    cols << COL_AMOUNT << COL_BALANCE;
    vals << nominal << balance;
    rg->setTblTotalData(cols, vals);
    applyVisibility(false);
}

void FGiftCartFiscal::onRowClicked(int row)
{
    if(row < 0 || isExpenseRow(row)) {
        return;
    }

    const int rows = fReportGrid->fModel->rowCount();
    const int firstChild = row + 1;

    if(firstChild >= rows || !isExpenseRow(firstChild)) {
        return;
    }

    const bool hide = !fReportGrid->fTableView->isRowHidden(firstChild);

    for(int child = firstChild; child < rows && isExpenseRow(child); ++child) {
        fReportGrid->fTableView->setRowHidden(child, hide);
    }

    setMark(row, hide ? QStringLiteral("+") : QString::fromUtf8("−"));
}

void FGiftCartFiscal::expandAll()
{
    applyVisibility(true);
}

void FGiftCartFiscal::collapseAll()
{
    applyVisibility(false);
}

bool FGiftCartFiscal::isExpenseRow(int row) const
{
    return fReportGrid->fModel->data(row, COL_CODE, Qt::EditRole).toString().trimmed().isEmpty();
}

void FGiftCartFiscal::setMark(int row, const QString &mark)
{
    TableModel *model = fReportGrid->fModel;

    if(model->data(row, COL_MARK, Qt::EditRole).toString() == mark) {
        return;
    }

    QList<QVariant> values;

    for(int col = 0; col < model->columnCount(); ++col) {
        values << model->data(row, col, Qt::EditRole);
    }

    values[COL_MARK] = mark;
    model->updateRowValues(row, values);
}

void FGiftCartFiscal::applyVisibility(bool expand)
{
    if(!fReportGrid || !fReportGrid->fModel || !fReportGrid->fTableView) {
        return;
    }

    TableModel *model = fReportGrid->fModel;
    QTableView *view = fReportGrid->fTableView;
    const int rows = model->rowCount();

    for(int row = 0; row < rows; ++row) {
        if(isExpenseRow(row)) {
            view->setRowHidden(row, !expand);
            model->setBackgroundColor(row, QColor(247, 247, 247));
            continue;
        }

        view->setRowHidden(row, false);
        model->setBackgroundColor(row, QColor(232, 240, 254));
        const bool hasChild = row + 1 < rows && isExpenseRow(row + 1);
        setMark(row, hasChild ? (expand ? QString::fromUtf8("−") : QStringLiteral("+")) : QString());
    }

    view->viewport()->update();
}
