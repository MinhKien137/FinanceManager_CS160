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

//StartDate, EndDate, lastTransactionDate, amount, name (source/category), key
struct RecurringRecord {
    tp StartDate, EndDate, LastDate, key;
    long long amount;
    std::string name;

    RecurringRecord () {}
    RecurringRecord (const tp &SD, const tp &ED, const tp &LD, const long long &MONEY, const std::string &NAME, const tp &KEY) {
        StartDate = SD;
        EndDate = ED;
        LastDate = LD;
        amount = MONEY;
        name = NAME;
        key = KEY;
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

public:
    explicit recurringTransactionManager(TransactionManager &transactionManager);

    bool addNewIncomeRecurring(const tp &startDate, const tp &endDate, const tp &currentDate, long long amount, const std::string &sourceName);
    bool addNewExpenseRecurring(const tp &startDate, const tp &endDate, const tp &currentDate, long long amount, const std::string &categoryName);

    void deleteRecurringIncome(RecurringDeque::NodePtr node);
    void deleteRecurringExpense(RecurringDeque::NodePtr node);

    bool checkRecurringIncome(const std::string &walletName, RecurringDeque::NodePtr node, const tp &currentDate, const std::string &description);
    bool checkRecurringExpense(const std::string &walletName, RecurringDeque::NodePtr node, const tp &currentDate, const std::string &description);

    bool checkAllIncomeTransaction(const std::string &walletName, const tp &currentDate, const std::string &description);
    bool checkAllExpenseTransaction(const std::string &walletName, const tp &currentDate, const std::string &description);

    long long getRecurringIncomeBySource(const std::string &sourceName, const tp &startDate, const tp &endDate);
    long long getRecurringExpenseByCategory(const std::string &categoryName, const tp &startDate, const tp &endDate);
    long long getTotalRecurringFlow(const tp &startDate, const tp &endDate);

    void displayHistory();   // after UI include
};