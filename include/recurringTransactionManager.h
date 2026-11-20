#pragma once

#include <string>
#include <tuple>

#include "object.h"
#include "hash.h"
#include "deque.h"
#include "date.h"
#include "bst.h"

class recurringTransactionManager{
private:
    BST_KEY recurringIncomeTree, recurringExpenseTree;
    BST_DATE recurringTransactionTree;
    DEQUE<Object> recurringHistory;
    //StartDate, EndDate, lastTransactionDate, amount, sourceName, key
    DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, string, std::tuple<int,int,int>>> recurringIncomeTransaction;
    DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, string, std::tuple<int,int,int>>> recurringExpenseTransaction;

public:
    recurringTransactionManager();
    bool addNewIncomeRecurring(std::tuple<int,int,int> &startDate, std::tuple<int,int,int> &endDate, std::tuple<int,int,int> currentDate, long long amount, std::string& sourceName,
    DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, string, std::tuple<int,int,int>>>* recurringIncomeTransaction);
    bool addNewExpenseRecurring(std::tuple<int,int,int> &startDate, std::tuple<int,int,int> &endDate, std::tuple<int,int,int> currentDate, long long amount, std::string& categoryName,
    DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, string, std::tuple<int,int,int>>>* recurringExpenseTransaction);
    void deleteRecurringIncome(DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, std::string, std::tuple<int,int,int>>>::Node* Node, DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, std::string&, std::tuple<int,int,int>>> &recurringIncomeTransaction);
    void deleteRecurringExpense(DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, std::string, std::tuple<int,int,int>>>::Node* Node, DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, std::string&, std::tuple<int,int,int>>> &recurringExpenseTransaction);
    bool checkRecurringIncome(std::string &walletName,DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, std::string, std::tuple<int,int,int>>>::Node* Node, std::tuple<int,int,int> &currentDate, DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, string&, std::tuple<int,int,int>>> &recurringIncomeTransaction, string &description);
    bool checkRecurringExpense(std::string &walletName,DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, std::string, std::tuple<int,int,int>>>::Node* Node, std::tuple<int,int,int> &currentDate, DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, string&, std::tuple<int,int,int>>> &recurringExpenseTransaction, string &description);
    bool checkAllIncomeTransaction(std::string &walletName, std::tuple<int,int,int> &currentDate, DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, std::string, std::tuple<int,int,int>>> &recurringIncomeTransaction, std::string &description);
    bool checkAllExpenseTransaction(std::string &walletName, std::tuple<int,int,int> &currentDate, DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, std::string, std::tuple<int,int,int>>> &recurringExpenseTransaction, std::string &description);
    long long getRecurringIncomeTransactionBySource(std::string &sourceName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate);
    long long getRecurringExpenseTransactionByCategory(std::string &categoryName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate);
    long long getTotalRecurringTransaction(const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate);
    
    //after UI include
    void displayHistory(DEQUE<Object>& history);

};

