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

    bool initWallets(const std::string &walletName, long long initBalance, const std::tuple <int, int, int> &date);

    bool recordIncome(const std::tuple <int, int ,int> &date, long long amount, const std::string &walletName, const std::string &sourceName, const std::string &description);
    bool recordExpense(const std::tuple <int, int ,int> &date, long long amount, const std::string &walletName, const std::string &categoryName, const std::string &description);

    long long getIncomeBySource(const std::string &sourceName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate);
    long long getExpenseByCategory(const std::string &categoryName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate);  

    long long getTransactionByWallet(const std::string &walletName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate,const bool &type);


    long long getNetBlanceByWallet(const std::string &walletName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate);

    long long getTotalIncome(const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate);

    long long getTotalExpense(const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate);

    long long getTotalFlow(const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate);

    void displayHistory();

    bool EditWallet(const std::string &walletName, const std::string &newWalletName, const std::string &newDescription);

    bool DeleteWallet(const std::string &walletName);

};