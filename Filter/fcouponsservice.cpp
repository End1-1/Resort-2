#include "fcouponsservice.h"
#include "ui_fcouponsservice.h"
#include "dlgtalonservicecreate.h"
#include "preferences.h"
#include "wreportgrid.h"
#include <QDialog>

namespace {

enum SpecialFilter {
    SpecialAll = 0,
    SpecialRegular = 1,
    SpecialElectronic = 2
};

enum UsageFilter {
    UsageAll = 0,
    UsageSoldNotUsed = 1
};

const char *couponServiceSql = R"(
select tig.f_id as `Կոդ`,  tig.f_name as `Տեսակ`, tig.f_price as `Գին`,
 COALESCE(td1.qty, 0) - COALESCE(td2.qty, 0) as `Սկիզբ`, (COALESCE(td1.qty, 0) - COALESCE(td2.qty, 0)) * tig.f_price as ``,
 coalesce(t4.qty4, 0) as `Մուտք`,  coalesce(t4.qty4, 0) * tig.f_price as ``,
 coalesce(t2.qty2, 0) as `Վաճառք`, coalesce(t2.qty2, 0) * tig.f_price as ``,
 coalesce(t3.qty3, 0) as `Սպառում`, coalesce(t3.qty3, 0) * tig.f_price as ``,
 COALESCE(td1.qty, 0) - COALESCE(td2.qty, 0)+coalesce(t4.qty4, 0)-coalesce(t2.qty2, 0) as `Մնացորդ`, (COALESCE(td1.qty, 0) - COALESCE(td2.qty, 0)+coalesce(t4.qty4, 0)-coalesce(t2.qty2, 0))*tig.f_price as ``

from talon_service_items_group tig

LEFT  JOIN (SELECT t1.f_group, COUNT(t1.f_id) as qty from talon_service t1
	inner join talon_documents_header h1 on h1.f_id=t1.f_trregister
     where h1.f_date<%1 %3 GROUP BY 1) td1 ON td1.f_group=tig.f_id

LEFT  JOIN (SELECT t1.f_group, COUNT(t1.f_id) as qty from talon_service t1
	inner join talon_documents_header h1 on h1.f_id=t1.f_trsale
     where h1.f_date<%1 %3 GROUP BY 1) td2 ON td2.f_group=tig.f_id


 left join (select t4.f_group , count(t4.f_group) as qty4 from talon_service t4
	inner join talon_documents_header h4 on h4.f_id=t4.f_trregister
     where h4.f_date between %1 and %2 %3
     group by 1) t4 on t4.f_group=tig.f_id

 left join (select t2.f_group , count(t2.f_group) as qty2 from talon_service t2
	inner join talon_documents_header h2 on h2.f_id=t2.f_trsale
     where h2.f_date between %1 and %2 %3
     group by 1) t2 on t2.f_group=tig.f_id

 left join (select t3.f_group , count(t3.f_group) as qty3 from talon_service t3
	inner join talon_documents_header h3 on h3.f_id=t3.f_trback
     where h3.f_date between %1 and %2 %3
     group by 1) t3 on t3.f_group=tig.f_id

 order by 1
)";

// Текущие остатки у клиентов: проданы, не использованы. Даты не участвуют.
const char *soldNotUsedSql = R"(
select tig.f_id as `Կոդ`,  tig.f_name as `Տեսակ`, tig.f_price as `Գին`,
 0 as `Սկիզբ`, 0 as ``,
 0 as `Մուտք`, 0 as ``,
 0 as `Վաճառք`, 0 as ``,
 0 as `Սպառում`, 0 as ``,
 coalesce(c.qty, 0) as `Մնացորդ`, coalesce(c.qty, 0) * tig.f_price as ``
from talon_service_items_group tig
left join (
    select t.f_group, count(t.f_id) as qty
    from talon_service t
    where coalesce(t.f_trsale, 0) > 0
      and coalesce(t.f_used, 0) = 0
      and coalesce(t.f_trback, 0) = 0
      %1
    group by t.f_group
) c on c.f_group = tig.f_id
order by 1
)";

const QList<int> sumColumns = {3, 4, 5, 6, 7, 8, 9, 10, 11, 12};

QString specialFilterSql(int filter)
{
    switch(filter) {
    case SpecialRegular:
        return QStringLiteral(" and coalesce(f_special, 0) <> 1 ");
    case SpecialElectronic:
        return QStringLiteral(" and coalesce(f_special, 0) = 1 ");
    default:
        return QString();
    }
}

} // namespace

FCouponsService::FCouponsService(QWidget *parent) :
    WFilterBase(parent),
    ui(new Ui::FCouponsService)
{
    ui->setupUi(this);
    ui->cbSpecial->addItem(tr("All"), SpecialAll);
    ui->cbSpecial->addItem(tr("Regular"), SpecialRegular);
    ui->cbSpecial->addItem(tr("Electronic"), SpecialElectronic);
    ui->cbUsage->addItem(tr("All"), UsageAll);
    ui->cbUsage->addItem(tr("Sold, not used"), UsageSoldNotUsed);
    connect(ui->cbUsage, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this](int) {
        const bool useDates = ui->cbUsage->currentData().toInt() != UsageSoldNotUsed;
        ui->leD1->setEnabled(useDates);
        ui->leD2->setEnabled(useDates);
    });
    fReportGrid->setupTabTextAndIcon(tr("Coupons of services"), ":/images/talon.png");
    if(WORKING_USERGROUP == 1) {
        fReportGrid->addToolBarButton(":/images/new.png", tr("New talons"), SLOT(createTalons()), this)
                ->setFocusPolicy(Qt::NoFocus);
    }
}

FCouponsService::~FCouponsService()
{
    delete ui;
}

void FCouponsService::apply(WReportGrid *rg)
{
    const QString special = specialFilterSql(ui->cbSpecial->currentData().toInt());
    QString query;
    if(ui->cbUsage->currentData().toInt() == UsageSoldNotUsed) {
        query = QString(soldNotUsedSql).arg(special);
    } else {
        query = QString(couponServiceSql)
                .arg(ui->leD1->dateMySql(),
                     ui->leD2->dateMySql(),
                     special);
    }
    rg->fModel->setSqlQuery(query);
    rg->fModel->apply(rg);
    QList<double> vals;
    rg->fModel->sumOfColumns(sumColumns, vals);
    rg->setTblTotalData(sumColumns, vals);
    rg->fTableView->resizeColumnsToContents();
}

QWidget *FCouponsService::firstElement()
{
    return ui->leD1;
}

QString FCouponsService::reportTitle()
{
    return tr("Coupon of service remains");
}

void FCouponsService::createTalons()
{
    DlgTalonServiceCreate d(this);
    if(d.exec() == QDialog::Accepted) {
        apply(fReportGrid);
    }
}
