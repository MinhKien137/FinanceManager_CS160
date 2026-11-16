#pragma once

#include <string>
#include <tuple>

#include "object.h"
#include "hash.h"
#include "deque.h"
#include "bst.h"



class TransactionManager {
private:
    BST_KEY walletsTree, incomeTree, expenseTree;
    BST_DATE allTransactionTree;

    DEQUE<Object> history;

    HASH hasher;
    int incomeCount, expenseCount;

    std::string generateIncomeId();
    std::string generateExpenseId();

public:
    TransactionManager();

    void initWallets(const std::string &walletName, long long initBalance, const std::tuple <int, int, int> &date);

    bool recordIncome(const std::tuple <int, int ,int> &date, long long amount, const std::string &walletName, const std::string &sourceName, const std::string &description);
    bool recordExpense(const std::tuple <int, int ,int> &date, long long amount, const std::string &walletName, const std::string &categoryName, const std::string &description);

    long long getIncomeBySource(const std::string &sourceName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate);
    long long getExpenseByCategory(const std::string &categoryName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate);  

    long long getWalletFlow(const std::string &walletName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate);

    long long getTotalFlow(const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate);

    void displayHistory();
    long long getWalletBalance(const std::string &walletName);
};