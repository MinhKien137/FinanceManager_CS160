#pragma once

#include <string>
#include <tuple>

#include "object.h"
#include "hash.h"
#include "deque.h"
#include "date.h"
#include "bst.h"
#include "TransactionManager.h"

class recurringTransactionManager {
public:
    using tripleTuple = std::tuple<int, int, int>;
    //StartDate, EndDate, lastTransactionDate, amount, name (source/category), key
    using RecurringRecord = std::tuple<tripleTuple, tripleTuple, tripleTuple, long long, std::string, tripleTuple>;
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

    bool addNewIncomeRecurring(const tripleTuple &startDate, const tripleTuple &endDate, const tripleTuple &currentDate, long long amount, const std::string &sourceName);
    bool addNewExpenseRecurring(const tripleTuple &startDate, const tripleTuple &endDate, const tripleTuple &currentDate, long long amount, const std::string &categoryName);

    void deleteRecurringIncome(RecurringDeque::NodePtr node);
    void deleteRecurringExpense(RecurringDeque::NodePtr node);

    bool checkRecurringIncome(const std::string &walletName, RecurringDeque::NodePtr node, const tripleTuple &currentDate, const std::string &description);
    bool checkRecurringExpense(const std::string &walletName, RecurringDeque::NodePtr node, const tripleTuple &currentDate, const std::string &description);

    bool checkAllIncomeTransaction(const std::string &walletName, const tripleTuple &currentDate, const std::string &description);
    bool checkAllExpenseTransaction(const std::string &walletName, const tripleTuple &currentDate, const std::string &description);

    long long getRecurringIncomeBySource(const std::string &sourceName, const tripleTuple &startDate, const tripleTuple &endDate);
    long long getRecurringExpenseByCategory(const std::string &categoryName, const tripleTuple &startDate, const tripleTuple &endDate);
    long long getTotalRecurringFlow(const tripleTuple &startDate, const tripleTuple &endDate);

    void displayHistory();   // after UI include
};