#ifndef ASEXPORTCONSTANTS_H
#define ASEXPORTCONSTANTS_H

#include <QMap>
#include <QString>

struct AsExportDishAccount
{
    QString buyerAccount;
    QString prepayAccount;
    QString cashlessAccount;
    QString vatAccount;
    QString ecoTax;
    QString expenseAccount;

    bool isEmpty() const
    {
        return buyerAccount.isEmpty()
               && prepayAccount.isEmpty()
               && cashlessAccount.isEmpty()
               && vatAccount.isEmpty()
               && ecoTax.isEmpty()
               && expenseAccount.isEmpty();
    }
};

struct AsExportDishAccounts
{
    QMap<int, AsExportDishAccount> items;

    void load();
    void save() const;
};

struct AsExportConstants
{
    qint64 docNumberStart = 1;
    QString buyer;
    QString buyerAccount;
    QString prepayAccount;
    QString cashlessAccount;
    QString cashlessAmount = QStringLiteral("0");
    QString prepayUsage = QStringLiteral("*");
    QString comment;
    QString vatCalcMethod = QStringLiteral("2");
    QString vatAccount;
    QString issueMethod = QStringLiteral("*");
    QString docStatus = QStringLiteral("1");
    QString vatLine = QStringLiteral("1");
    QString transType = QStringLiteral("1");
    QString ecoTax = QStringLiteral("0");
    QString expenseAccount;
    QString revenueAccount;

    void load();
    void save() const;
    bool isValid(QString *errorMessage = nullptr) const;
};

#endif // ASEXPORTCONSTANTS_H
