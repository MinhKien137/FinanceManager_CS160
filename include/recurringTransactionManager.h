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

    std::string walletName;
    std::string description;

    int originDay;

    RecurringRecord () {}
    RecurringRecord (const tp &StartDate, const tp &EndDate, const long long &MONEY,
                     const std::string &NAME, const tp &KEY,
                     const std::string &WALLET, const std::string &DESC) {
        StartDate   = StartDate;
        EndDate     = EndDate;
        LastDate    = StartDate;  
        amount      = MONEY;
        name        = NAME;
        key         = KEY;
        walletName  = WALLET;
        description = DESC;
        originDay   = std::get<2>(StartDate); 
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

    bool addNewIncomeRecurring(const tp &startDate, const tp &endDate, long long amount, const std::string &sourceName, const std::string &walletName, const std::string &description);
    bool addNewExpenseRecurring(const tp &startDate, const tp &endDate, long long amount, const std::string &categoryName, const std::string &walletName, const std::string &description);

    void deleteRecurringIncome(RecurringDeque::NodePtr node);
    void deleteRecurringExpense(RecurringDeque::NodePtr node);
    
    bool deleteRecurringIncomeByUser(const std:: string &walletName, const std::string &sourceName);
    bool deleteRecurringExpenseByUser(const std:: string &walletName, const std::string &categoryName);
    
    bool checkRecurringIncome(RecurringDeque::NodePtr node, const tp &currentDate);
    bool checkRecurringExpense(RecurringDeque::NodePtr node, const tp &currentDate);

    bool checkAllIncomeTransaction(const tp &currentDate);
    bool checkAllExpenseTransaction(const tp &currentDate);

    long long getRecurringIncomeBySource(const std::string &sourceName, const tp &startDate, const tp &endDate);
    long long getRecurringExpenseByCategory(const std::string &categoryName, const tp &startDate, const tp &endDate);
    long long getTotalRecurringFlow(const tp &startDate, const tp &endDate);

    void displayHistory();   // after UI include
};