#include "reportprint.h"
#include "debtpay.h"
#include "branchstoremap.h"
#include "c5printing.h"
#include "database2.h"
#include "defrest.h"
#include "preferences.h"
#include "restaurantc5print.h"
#include "utils.h"
#include <QDateTime>

ReportPrint::ReportPrint() :
    QObject(),
    Base()
{
}

void ReportPrint::printTotal(const QDate &date, const QString &printedBy, const QString &prn,
                             const QString &reportTitle)
{
    ReceiptPrinter printer(prn.isEmpty() ? QStringLiteral("local") : prn);
    C5Printing p;
    setupC5Printing(p, printer.printer());
    const int bs = receiptFontPt(10);

    // Логотип
    p.image("./logo_print.png", Qt::AlignHCenter);
    p.br();

    // Заголовок
    p.setFontSize(bs + 4);
    p.setFontBold(true);
    p.ctext(reportTitle.isEmpty() ? tr("CASH TOTAL REPORT") : reportTitle);
    p.br();

    p.setFontSize(bs);
    p.setFontBold(false);
    p.lrtext(tr("Տպված է"), printedBy); // Твой перевод
    p.br();
    p.lrtext(tr("Ամսաթիվ"), date.toString(def_date_format)); // Твой перевод
    p.br();
    p.line();
    p.br();

    // Расчет по мойке (500 драм)
    double totalff = totalx500(date);

    // 2. БД и Основной запрос
    Db b = Preferences().getDatabase(Base::fDbName);
    Database2 db2;
    db2.open(b.dc_main_host, b.dc_main_path, b.dc_main_user, b.dc_main_pass);

    db2[":f_state"] = ORDER_STATE_CLOSED;
    db2[":f_dateCash"] = date;
    db2[":f_branch"] = defrest(dr_branch).toInt();

    // Группировка по 1, 2, 3, 4, 5, 8 как в оригинале
    db2.exec("select h.f_name as f_hallname, oh.f_paymentModeComment as f_paymentmodecomment, "
             "t.f_name as f_table_name, oh.f_id, oh.f_paymentModeComment, "
             "sum(d.f_total) as f_total, sum(d.f_totalUSD) as f_totalUSD, oc.f_govnumber, hp.f_discountcard "
             "from o_Header oh "
             "left join o_header_payment hp on hp.f_id=oh.f_id "
             "inner join r_table t on t.f_id=oh.f_table "
             "inner join o_dish d on d.f_header=oh.f_id "
             "left join r_store h on h.f_id=d.f_store "
             "left join o_car oc on oc.f_order=oh.f_id "
             "where oh.f_state=:f_state and d.f_state=1 "
             "and oh.f_dateCash=:f_dateCash and oh.f_branch=:f_branch "
             "group by 1, 2, 3, 4, 5, 8, 9 "
             "order by h.f_id, oh.f_paymentModeComment, oh.f_id ");

    QString currHall = "";
    QString currPayment = "";
    double grandTotal = 0, total = 0, total2 = 0;
    int grandCount = 0, count = 0;

    auto printGroupTotal = [&]() {
        if (count == 0)
            return;
        p.line();
        p.setFontBold(true);
        p.ltext(tr("Total for ") + currHall + "/" + currPayment, 0);
        p.br();
        p.ltext(QString::number(count), 40);
        p.rtext(float_str(total, 2));
        p.br();

        if (total2 > 0.1 && qAbs(total2 - total) > 0.1) {
            p.rtext("Նվ[" + float_str(total2, 2) + "]");
            p.br();
        }
        if (currHall.contains(QString::fromUtf8("ԱՎՏՈԼՎԱՑՈՒՄ"))) {
            p.rtext("Աշ[" + float_str(totalff, 2) + "]");
            p.br();
        }
        p.setFontBold(false);
        p.br();
        grandTotal += total;
        grandCount += count;
    };

    while (db2.next()) {
        QString rowHall = db2.string("f_hallname");
        QString rowPayment = db2.string("f_paymentmodecomment");

        if (currHall != rowHall || currPayment != rowPayment) {
            printGroupTotal();
            total = 0;
            total2 = 0;
            count = 0;
            currHall = rowHall;
            currPayment = rowPayment;

            p.setFontBold(true);
            p.ctext(currHall + "/" + currPayment);
            p.br();
            p.line();
            p.setFontBold(false);
        }

        double s1 = db2.doubleValue("f_total");
        double s2 = db2.doubleValue("f_totalUSD");
        total += s1;
        total2 += s2;
        count++;

        p.ltext(db2.string("f_table_name") + "/" + db2.string("f_govnumber"), 0);
        p.ltext(db2.string("f_id"), 30);

        QString s3 = float_str(s1, 2);
        if (s1 < s2) {
            s3 = QString("%1 [%2]").arg(float_str(s1, 2), float_str(s2, 2));
        }
        p.rtext(s3);
        p.br();

        if (!db2.string("f_paymentmodecomment").isEmpty()) {
            p.ltext(db2.string("f_paymentmodecomment"), 20);
            p.br();
        }
    }
    printGroupTotal();

    // Общий итог
    p.line();
    p.setFontBold(true);
    p.ltext(tr("Ընդամենը"), 0); // Твой перевод Grand Total
    p.br();
    p.ltext(QString::number(grandCount), 40);
    p.rtext(float_str(grandTotal, 2));
    p.br();
    p.line();
    p.br();

    // 3. Common
    db2[":f_dateCash"] = date;
    db2[":f_state"] = ORDER_STATE_CLOSED;
    db2[":f_branch"] = defrest(dr_branch).toInt();
    db2.exec("select sum(p.f_cash) as f_cash, sum(p.f_card) as f_card, "
             "sum(p.f_coupon) as f_coupon, sum(p.f_bank) as f_bank, sum(p.f_debt) as f_debt, sum(p.f_discount) as f_discount, "
             "sum(p.f_couponservice) as f_couponservice, sum(p.f_idram) as f_idram "
             "from o_header_payment p "
             "left join o_header h on h.f_id=p.f_id "
             "where h.f_state=:f_state and h.f_dateCash=:f_dateCash and h.f_branch=:f_branch ");

    double commCash = 0, commCard = 0, commIdram = 0, commCoupon = 0, commService = 0, commBank = 0, commDebt = 0;
    if (db2.next()) {
        commCash = db2.doubleValue("f_cash");
        commCard = db2.doubleValue("f_card");
        commIdram = db2.doubleValue("f_idram");
        commCoupon = db2.doubleValue("f_coupon");
        commService = db2.doubleValue("f_couponservice");
        commBank = db2.doubleValue("f_bank");
        commDebt = db2.doubleValue("f_debt");

        p.ctext(tr("Common"));
        p.br();
        auto row = [&](QString l, double v) {
            if (v > 0.01) {
                p.ltext(l, 0);
                p.rtext(float_str(v, 2));
                p.br();
            }
        };
        row(tr("Կանխիկ"), commCash);
        row(tr("Քարտ"), commCard);
        row("Իդրամ", commIdram);
        row("Նվեր քարտ", commCoupon);
        row("Ավտոլվացման կտրոն", commService);
        row(QStringLiteral("Փոխանցում"), commBank);
        row(QStringLiteral("Պարտք"), commDebt);
        row(tr("Զեղչ"), db2.doubleValue("f_discount"));
    }

    double debtPayCash = 0;
    double debtPayCard = 0;
    double debtPayTalon = 0;
    double debtPayPrepaid = 0;
    int debtPayCount = 0;

    db2[":f_date"] = date;
    db2[":f_branch"] = defrest(dr_branch).toInt();
    const int utcOffsetSec = QDateTime::currentDateTime().offsetFromUtc();
    db2.exec(QStringLiteral(
                 "select pay.f_order, pay.f_govnumber, pay.f_debt, pay.f_datetime as f_pay_dt, pay.f_payment_mode, "
                 "(select min(pos.f_datetime) from o_header_debt pos "
                 " where pos.f_order=pay.f_order and pos.f_debt > 0.001) as f_debt_dt "
                 "from o_header_debt pay "
                 "inner join o_header oh on oh.f_id=pay.f_order "
                 "where pay.f_debt < -0.001 and date(pay.f_datetime + interval %1 second)=:f_date and oh.f_branch=:f_branch "
                 "order by pay.f_datetime, pay.f_order").arg(utcOffsetSec));

    while(db2.next()) {
        if(debtPayCount == 0) {
            p.line();
            p.br();
            p.setFontBold(true);
            p.ctext(tr("Debt payment"));
            p.br();
            p.ltext(tr("Order"), 0);
            p.ltext(tr("Plate"), 18);
            p.ltext(tr("Debt from"), 32);
            p.ltext(tr("Payment date"), 52);
            p.ltext(tr("Mode"), 72);
            p.br();
            p.line();
            p.setFontBold(false);
        }

        debtPayCount++;
        const double amount = db2.doubleValue("f_debt");
        const int paymentMode = db2.integer("f_payment_mode");

        switch(paymentMode) {
        case DebtPay::PAYMENT_CASH:
            debtPayCash += amount;
            break;
        case DebtPay::PAYMENT_CARD:
            debtPayCard += amount;
            break;
        case DebtPay::PAYMENT_TALON:
            debtPayTalon += amount;
            break;
        case DebtPay::PAYMENT_PREPAID:
            debtPayPrepaid += amount;
            break;
        }

        QString modeName;

        switch(paymentMode) {
        case DebtPay::PAYMENT_CASH:
            modeName = tr("Cash");
            break;
        case DebtPay::PAYMENT_CARD:
            modeName = tr("Card");
            break;
        case DebtPay::PAYMENT_TALON:
            modeName = tr("Talon");
            break;
        case DebtPay::PAYMENT_PREPAID:
            modeName = tr("Prepaid card");
            break;
        default:
            modeName = QString::number(paymentMode);
            break;
        }

        const QDateTime debtCreated = DebtPay::utcToLocal(db2.dateTimeValue("f_debt_dt"));
        const QString debtCreatedText = debtCreated.isValid()
                                        ? debtCreated.toString("yyyy-MM-dd HH:mm")
                                        : "-";
        const QDateTime paidAt = DebtPay::utcToLocal(db2.dateTimeValue("f_pay_dt"));
        const QString paidAtText = paidAt.isValid()
                                   ? paidAt.toString("yyyy-MM-dd HH:mm")
                                   : "-";

        p.ltext(db2.string("f_order"), 0);
        p.ltext(db2.string("f_govnumber"), 18);
        p.ltext(debtCreatedText, 32);
        p.ltext(paidAtText, 52);
        p.ltext(modeName, 72);
        p.rtext(float_str(amount, 2));
        p.br();
    }

    if(debtPayCount > 0) {
        p.line();
        p.setFontBold(true);
        p.ltext(tr("Debt payment total"), 0);
        p.br();
        p.setFontBold(false);

        auto debtPayRow = [&](const QString &label, double value) {
            if(value < -0.01) {
                p.ltext(label, 0);
                p.rtext(float_str(value, 2));
                p.br();
            }
        };

        debtPayRow(tr("Cash"), debtPayCash);
        debtPayRow(tr("Card"), debtPayCard);
        debtPayRow(tr("Talon"), debtPayTalon);
        debtPayRow(tr("Prepaid card"), debtPayPrepaid);
        debtPayRow(tr("Total"), debtPayCash + debtPayCard + debtPayTalon + debtPayPrepaid);
    }

    // 4. Salary & Deduction
    p.line();
    p.br();
    p.ctext(tr("Salary"));
    p.br();

    db2[":f_state1"] = ORDER_STATE_CLOSED;
    db2[":f_state2"] = DISH_STATE_READY;
    db2[":f_dateCash"] = date;
    db2[":f_store"] = storealias(2);
    db2[":f_branch"] = defrest(dr_branch).toInt();
    db2.exec("select sum(d.f_qty)*1000 as f_deduction from o_dish d "
             "left join o_header h on h.f_id=d.f_header "
             "where h.f_state=:f_state1 and d.f_state=:f_state2 "
             "and h.f_dateCash=:f_dateCash and d.f_store=:f_store and h.f_branch=:f_branch ");

    double minusFromSalary = db2.next() ? db2.doubleValue("f_deduction") : 0;

    db2[":f_date"] = date;
    db2[":f_branch"] = defrest(dr_branch).toInt();
    db2.exec("select f_comment, abs(f_amount) as f_amount from c_cash "
             "where f_branch=:f_branch and f_date=:f_date and f_debit=1 and f_credit=2 ");

    double totalSalary = 0;
    while (db2.next()) {
        p.ltext(db2.string("f_comment"), 0);
        p.rtext(float_str(db2.doubleValue("f_amount"), 2));
        p.br();
        totalSalary += db2.doubleValue("f_amount");
    }

    // 5. Total Finally
    p.line();
    p.br();
    p.setFontBold(true);
    p.ctext(tr("Total Finally"));
    p.br();
    p.setFontBold(false);

    double finalWashTotal = commCash + commCard + commDebt + commCoupon + commIdram + commService;

    p.ltext(tr("Total"), 0);
    p.rtext(float_str(finalWashTotal, 2));
    p.br();
    p.ltext(tr("Քարտ"), 0);
    p.rtext(float_str(commCard, 2));
    p.br();
    p.ltext("Իդրամ", 0);
    p.rtext(float_str(commIdram, 2));
    p.br();

    // Бонусные карты 555
    db2[":f_state"] = ORDER_STATE_CLOSED;
    db2[":f_dateCash"] = date;
    db2[":f_branch"] = defrest(dr_branch).toInt();
    db2.exec("select hp.f_id, concat_ws(' ', 'Նվեր քարտ', right(f_discountcard, 4)) as bb from o_header oh "
             "left join o_header_payment hp on hp.f_id=oh.f_id "
             "where oh.f_state=:f_state and oh.f_dateCash=:f_dateCash "
             "and hp.f_discountcard like '555%' and oh.f_branch=:f_branch ");
    while (db2.next()) {
        p.ltext(db2.string("f_id") + " " + db2.string("bb"));
        p.br();
    }

    p.ltext("Ավտոլվացման կտրոն", 0);
    p.rtext(float_str(commService, 2));
    p.br();
    p.ltext(QStringLiteral("Փոխանցում"), 0);
    p.rtext(float_str(commBank, 2));
    p.br();
    p.ltext(QStringLiteral("Պարտք"), 0);
    p.rtext(float_str(commDebt, 2));
    p.br();
    p.ltext("Պահում (1000դրամ)", 0);
    p.rtext(float_str(minusFromSalary, 2));
    p.br();
    p.ltext(tr("Salary"), 0);
    p.rtext(float_str(totalSalary, 2));
    p.br();

    if(debtPayCount > 0) {
        p.ltext(tr("Debt payment cash"), 0);
        p.rtext(float_str(-debtPayCash, 2));
        p.br();
    }

    p.line();
    p.setFontBold(true);
    p.ltext(tr("Finally"), 0);
    p.rtext(float_str(commCash - debtPayCash, 2));
    p.br();

    printC5(p, printer.printer());
}

void ReportPrint::printSessionCloseTotal(const QString &printedBy, const QString &prn)
{
    printTotal(WORKING_DATE, printedBy, prn, QStringLiteral("ՀԵՐԹԱՓՈԽԻ ԱՄԹՈԹՈՒՄ"));
}

void ReportPrint::printTotalShort(const QDate &date, const QString &printedBy, const QString &prn)
{
    ReceiptPrinter printer(prn.isEmpty() ? QStringLiteral("local") : prn);
    C5Printing p;
    setupC5Printing(p, printer.printer());
    const int bs = receiptFontPt(10);

    p.image("./logo_print.png", Qt::AlignHCenter);
    p.br();

    p.setFontSize(bs + 4);
    p.setFontBold(true);
    p.ctext(tr("CASH TOTAL REPORT"));
    p.br();

    p.setFontSize(bs);
    p.setFontBold(false);
    p.ltext(tr("Printed by ") + printedBy, 0);
    p.br();
    p.ltext(tr("Date") + ": " + date.toString(def_date_format), 0);
    p.br();
    p.line();
    p.br();

    double totalff = totalx500(date);
    Db b = Preferences().getDatabase(Base::fDbName);
    Database2 db2;
    db2.open(b.dc_main_host, b.dc_main_path, b.dc_main_user, b.dc_main_pass);

    db2[":f_dateCash"] = date;
    db2[":f_state"] = ORDER_STATE_CLOSED;
    db2[":f_branch"] = defrest(dr_branch).toInt();

    db2.exec("select hh.f_name, count(distinct(h.f_id)) as qty, "
             "sum(d.f_total) as f_total, sum(d.f_totalusd) as f_total2 "
             "from o_dish d "
             "inner join o_header h on h.f_id=d.f_header "
             "left join r_hall hh on hh.f_id=h.f_hall "
             "where h.f_state=:f_state and h.f_dateCash=:f_dateCash and d.f_state=1 and h.f_branch=:f_branch "
             "group by 1");

    while (db2.next()) {
        QString hallName = db2.string("f_name");
        double fTotal = db2.doubleValue("f_total");
        double fTotal2 = db2.doubleValue("f_total2");

        p.setFontBold(true);
        p.ctext(hallName);
        p.br();
        p.setFontBold(false);

        p.ltext(db2.string("qty"), 0);
        p.rtext(float_str(fTotal, 2));
        p.br();

        // ВОТ ТУТ БЫЛА ОШИБКА: используем f_total2 для расчетов мойки
        if (hallName.contains(QString::fromUtf8("ԱՎՏՈԼՎԱՑՈՒՄ"), Qt::CaseInsensitive)) {
            p.rtext("Աշխատավարձ[" + float_str(totalff, 2) + "]");
            p.br();
            // Считаем удержание именно от f_total2
            p.rtext("Պահում[" + float_str(fTotal2 - totalff, 2) + "]");
            p.br();
        }

        // Логика бонуса/подарка
        if (fTotal2 - fTotal > 0.001) {
            p.rtext("Նվեր[" + float_str(fTotal2 - fTotal, 2) + "]");
            p.br();
        }

        p.line();
        p.br(10);
    }

    // Зарплаты (Salary)
    p.br(10);
    p.setFontBold(true);
    p.ctext(tr("Salary"));
    p.br();
    p.setFontBold(false);

    db2[":f_date"] = date;
    db2[":f_branch"] = defrest(dr_branch).toInt();
    db2.exec("select c.f_comment, abs(c.f_amount) as f_amount from c_cash c "
             "where f_branch=:f_branch and f_date=:f_date and f_debit=1 and f_credit=2");

    double totalSalary = 0;
    while (db2.next()) {
        double amt = db2.doubleValue("f_amount");
        p.ltext(db2.string("f_comment"), 0);
        p.rtext(float_str(amt, 2));
        p.br();
        totalSalary += amt;
    }

    p.br(10);
    p.line();

    // Итоговый блок
    db2[":f_dateCash"] = date;
    db2[":f_state"] = ORDER_STATE_CLOSED;
    db2[":f_branch"] = defrest(dr_branch).toInt();
    db2.exec("select sum(p.f_cash) as f_cash, sum(p.f_card) as f_card, "
             "sum(p.f_coupon) as f_coupon, sum(p.f_bank) as f_bank, sum(p.f_debt) as f_debt, sum(p.f_discount) as f_discount "
             "from o_header_payment p "
             "left join o_header h on h.f_id=p.f_id "
             "where h.f_branch=:f_branch and h.f_state=:f_state and h.f_dateCash=:f_dateCash");

    if (db2.next()) {
        double fCash = db2.doubleValue("f_cash");
        double fCard = db2.doubleValue("f_card");
        double fBank = db2.doubleValue("f_bank");
        double fDebt = db2.doubleValue("f_debt");
        double fCoupon = db2.doubleValue("f_coupon");

        p.setFontBold(true);
        p.ctext(tr("Total Finally"));
        p.br();
        p.setFontBold(false);

        p.ltext(tr("Total"), 0);
        p.rtext(float_str(fCash + fCard + fBank + fDebt + fCoupon, 2));
        p.br();

        p.ltext(tr("Card"), 0);
        p.rtext(float_str(fCard, 2));
        p.br();

        p.ltext(QStringLiteral("Փոխանցում"), 0);
        p.rtext(float_str(fBank, 2));
        p.br();

        p.ltext(QStringLiteral("Պարտք"), 0);
        p.rtext(float_str(fDebt, 2));
        p.br();

        p.ltext(tr("Salary"), 0);
        p.rtext(float_str(totalSalary, 2));
        p.br();

        p.line();
        p.setFontBold(true);
        p.ltext(tr("Finally"), 0);
        p.rtext(float_str(fCash, 2));
        p.br();
    }

    p.br(20);
    p.ctext("_");

    printC5(p, printer.printer());
}

double ReportPrint::totalx500(const QDate &date)
{
    ReportPrint rp;
    DatabaseResult drsal1;
    rp.fDbBind[":f_state1"] = ORDER_STATE_CLOSED;
    rp.fDbBind[":f_state2"] = DISH_STATE_READY;
    rp.fDbBind[":f_dateCash"] =  date;
    rp.fDbBind[":f_store"] = storealias(2);
    rp.fDbBind[":f_branch"] = defrest(dr_branch).toInt();
    drsal1.select(rp.fDb, "select sum(d.f_totalUSD) as f_total from o_dish d "
                          "left join o_header h on h.f_id=d.f_header "
                          "where h.f_state=:f_state1 and d.f_state=:f_state2 and h.f_branch=:f_branch "
                          "and h.f_dateCash=:f_dateCash and d.f_store=:f_store", rp.fDbBind);
    double totalff = drsal1.value("f_total").toDouble();
    rp.fDbBind[":f_state1"] = ORDER_STATE_CLOSED;
    rp.fDbBind[":f_state2"] = DISH_STATE_READY;
    rp.fDbBind[":f_dateCash"] =  date;
    rp.fDbBind[":f_store"] = storealias(2);
    rp.fDbBind[":f_branch"] = defrest(dr_branch).toInt();
//    drsal1.select(rp.fDb,
//                 QString("select sum(d.f_qty)*1000 as f_deduction, sum(d.f_totalUSD) as f_total from o_dish d "
//                 "left join o_header h on h.f_id=d.f_header "
//                 "where h.f_state=:f_state1 and d.f_state=:f_state2 "
//                 "and h.f_dateCash=:f_dateCash and d.f_store=:f_store and h.f_branch=:f_branch "
//                "and d.f_dish not in (%1)").arg("159,171,158,169,153,165,386,387,388,389,390,391"), rp.fDbBind);
    drsal1.select(rp.fDb,
                  QString("select sum(d.f_qty)*1000 as f_deduction, sum(d.f_totalUSD) as f_total from o_dish d "
            "left join o_header h on h.f_id=d.f_header "
            "where h.f_state=:f_state1 and d.f_state=:f_state2 "
            "and h.f_dateCash=:f_dateCash and d.f_store=:f_store and h.f_branch=:f_branch "), rp.fDbBind);
    totalff -= drsal1.value("f_deduction").toDouble();
    return totalff;
}

QString ReportPrint::debtPaymentModeName(int paymentMode)
{
    switch(paymentMode) {
    case DebtPay::PAYMENT_CASH:
        return tr("Cash");
    case DebtPay::PAYMENT_CARD:
        return tr("Card");
    case DebtPay::PAYMENT_TALON:
        return tr("Talon");
    case DebtPay::PAYMENT_PREPAID:
        return tr("Prepaid card");
    default:
        return QString::number(paymentMode);
    }
}

void ReportPrint::printDebtPaymentReceipt(int orderId,
                                          const QString &govNumber,
                                          double amount,
                                          int paymentMode)
{
    if(orderId <= 0 || amount <= 0.001) {
        return;
    }

    Db b = Preferences().getDatabase(Base::fDbName);
    Database2 db2;

    if(!db2.open(b.dc_main_host, b.dc_main_path, b.dc_main_user, b.dc_main_pass)) {
        return;
    }

    db2[":f_id"] = orderId;
    db2.exec("select oh.f_dateOpen "
             "from o_header oh "
             "where oh.f_id=:f_id");

    QDateTime orderDate;

    if(db2.next()) {
        orderDate = db2.dateTimeValue("f_dateOpen");
    }

    const QString printerName = defrest(dr_first_receipt_printer);

    if(printerName.isEmpty()) {
        return;
    }

    const QDateTime payDate = QDateTime::currentDateTime();
    ReceiptPrinter receiptPrinter(printerName);
    C5Printing p;
    setupC5Printing(p, receiptPrinter.printer());
    p.image("./logo_print.png", Qt::AlignHCenter);
    p.br();

    p.setFontSize(receiptFontPt(13));
    p.setFontBold(true);
    p.ctext(tr("Debt payment"));
    p.br();

    p.setFontSize(receiptFontPt(9));
    p.setFontBold(false);
    p.lrtext(tr("Order"), QString::number(orderId));
    p.br();
    p.lrtext(tr("Plate"), govNumber);
    p.br();
    p.lrtext(tr("Order date"),
             orderDate.isValid() ? orderDate.toString("yyyy-MM-dd HH:mm") : QString("-"));
    p.br();
    p.lrtext(tr("Payment date"), payDate.toString("yyyy-MM-dd HH:mm"));
    p.br();
    p.lrtext(tr("Payment mode"), debtPaymentModeName(paymentMode));
    p.br();
    p.lrtext(tr("Amount"), float_str(amount, 2));
    p.br();
    p.line();
    for(int i = 0; i < 15; ++i) {
        p.br();
    }
    p.ctext("-+-+-+-+-+-+-+-");
    printC5(p, receiptPrinter.printer());
}
