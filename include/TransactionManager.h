#pragma once

#include <string>
#include <tuple>

#include "object.h"
#include "deque.h"
#include "hash.h"
#include "bst.h"

class TransactionManager {
private:
    DEQUE<Object> history;

    int incomeCount, expenseCount;

public:
    TransactionManager();

    bool initWallets(const std::string &walletName, long long initBalance, const tp &date);

    bool recordIncome(const tp &date, long long amount, const std::string &walletName, const std::string &sourceName, const std::string &description);
    bool recordExpense(const tp &date, long long amount, const std::string &walletName, const std::string &categoryName, const std::string &description);

    long long getIncomeBySource(const std::string &sourceName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate);
    long long getExpenseByCategory(const std::string &categoryName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate);  

    long long getTransactionByWallet(const std::string &walletName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate,const bool &type);



    long long getNetBalanceByWallet(const std::string &walletName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate);

    long long getTotalIncome(const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate);

    long long getTotalExpense(const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate);

    long long getTotalFlow(const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate);

    void displayHistory();

    long long getWalletBalance(const std::string &walletName);

    bool DeleteWallet(const std::string &walletName);

    int EditWallet(const std::string &walletName, const std::string &newWalletName, const std::string &newDescription);

    bool addIncomeSource(const std::string &sourceName, const std::string &description, const tp &date);
    bool addExpenseCategory(const std::string &categoryName, const std::string &description, const tp &date);

    bool DeleteIncomeSource(const std::string &sourceName);
    bool DeleteExpenseCategory(const std::string &categoryName);

    int EditIncomeSource(const std::string &sourceName, const std::string &newSourceName);
    int EditExpenseCategory(const std::string &categoryName, const std::string &newCategoryName);
};

extern TransactionManager manager;
