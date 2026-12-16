#pragma once

#include <string>
#include <tuple>

#include "object.h"
#include "hash.h"
#include "deque.h"
#include "date.h"
#include "bst.h"
#include "TransactionManager.h"

using tp = std::tuple <int, int, int>;

struct RecurringRecord {
    tp StartDate, EndDate, LastDate, key;
    long long amount;
    std::string name;

    std::string walletName;
    std::string description;

    int originDay;

    int doneMonths;

    RecurringRecord() : amount(0), originDay(0), doneMonths(0) {}

    RecurringRecord(const tp &SD, const tp &ED, const long long &MONEY,
                    const std::string &NAME, const tp &KEY,
                    const std::string &WALLET, const std::string &DESC) {
        StartDate   = SD;
        EndDate     = ED;
        LastDate    = SD;         // kept for display / history only
        amount      = MONEY;
        name        = NAME;
        key         = KEY;
        walletName  = WALLET;
        description = DESC;
        originDay   = std::get<2>(SD);
        doneMonths  = 0;          // no transactions issued yet
    }
};

class recurringTransactionManager {
public:
    using RecurringDeque = DEQUE<RecurringRecord>;

private:
    TransactionManager &transactionManager; 

    BST_KEY recurringIncomeTree, recurringExpenseTree;
    BST_DATE recurringTransactionTree;

    DEQUE<Object> recurringHistory;
    RecurringDeque recurringIncomeTransaction;
    RecurringDeque recurringExpenseTransaction;

    void appendRecurringHistory(const Object &obj);
    void saveRecurringHistory();
    void rebuildHistoryTrees();
    int purgeHistory(int type, const std::string &name, const std::string &walletName);
    int renameHistory(int type, const std::string &oldName, const std::string &newName);

public:
    explicit recurringTransactionManager(TransactionManager &transactionManager);

    bool addNewIncomeRecurring(const tp &startDate, const tp &endDate, long long amount, const std::string &sourceName, const std::string &walletName, const std::string &description);
    bool addNewExpenseRecurring(const tp &startDate, const tp &endDate, long long amount, const std::string &categoryName, const std::string &walletName, const std::string &description);

    void deleteRecurringIncome(RecurringDeque::NodePtr node);
    void deleteRecurringExpense(RecurringDeque::NodePtr node);
    
    bool deleteRecurringIncomeByUser(const std::string &walletName, const std::string &sourceName);
    bool deleteRecurringExpenseByUser(const std::string &walletName, const std::string &categoryName);
    
    bool checkRecurringIncome(RecurringDeque::NodePtr node, const tp &currentDate);
    bool checkRecurringExpense(RecurringDeque::NodePtr node, const tp &currentDate);

    bool checkAllIncomeTransaction(const tp &currentDate, const std::string &walletName = "");
    bool checkAllExpenseTransaction(const tp &currentDate, const std::string &walletName = "");

    long long getRecurringIncomeBySource(const std::string &sourceName, const tp &startDate, const tp &endDate);
    long long getRecurringExpenseByCategory(const std::string &categoryName, const tp &startDate, const tp &endDate);

    void saveRecurringRules();
    void loadRecurringRules();
    void loadRecurringHistory();

    void renameWalletInRules(const std::string &oldWalletName, const std::string &newWalletName);
    void removeWalletRules(const std::string &walletName);

    int removeRulesBySource(const std::string &sourceName);
    int removeRulesByCategory(const std::string &categoryName);

    int renameSourceInRules(const std::string &oldName, const std::string &newName);
    int renameCategoryInRules(const std::string &oldName, const std::string &newName);
};
