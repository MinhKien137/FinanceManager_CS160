#pragma once

#include <string>
#include <tuple>

#include "account.h"
#include "object.h"
#include "deque.h"
#include "array.h"
#include "hash.h"
#include "bst.h"

extern std::string currentWallet;
extern std::tuple <int, int, int> currentWalletKey;

constexpr long long MAX_MONEY   = 1000000000000000LL;    // 10^15
constexpr long long MAX_BALANCE = 100000000000000000LL;  // 10^17

const std::string INITIAL_BALANCE_NAME = "Initial Balance";

class recurringTransactionManager;

class TransactionManager {
private:
    DEQUE<Object> history;

    int incomeCount, expenseCount;

public:
    TransactionManager();

    bool initWallets(const std::string &walletName, long long initBalance, const tp &date);

    bool recordIncome(const tp &date, long long amount, const std::string &walletName, const std::string &sourceName, const std::string &description);
    bool recordExpense(const tp &date, long long amount, const std::string &walletName, const std::string &categoryName, const std::string &description);


    long long getIncomeBySource(const std::string &sourceName, const tp &startDate, const tp &endDate);
    long long getExpenseByCategory(const std::string &categoryName, const tp &startDate, const tp &endDate);  

    long long getTransactionByWallet(const std::string &walletName, const tp &startDate, const tp &endDate,const bool &type);

    long long getNetBalanceByWallet(const std::string &walletName, const tp &startDate, const tp &endDate);

    long long getTotalIncome(const tp &startDate, const tp &endDate);

    long long getTotalExpense(const tp &startDate, const tp &endDate);

    long long getTotalFlow(const tp &startDate, const tp &endDate);

    long long getTotalBalanceWallets(const std::string &WalletName);

    void displayHistory(const std::string &walletName, const tp &startDate, const tp &endDate);

    long long getWalletBalance(const std::string &walletName);

    bool DeleteWallet(const std::string &walletName);

    int EditWallet(const std::string &walletName, const std::string &newWalletName, const std::string &newDescription);

    bool addIncomeSource(const std::string &sourceName, const std::string &description, const tp &date);
    bool addExpenseCategory(const std::string &categoryName, const std::string &description, const tp &date);

    bool DeleteIncomeSource(const std::string &sourceName);
    bool DeleteExpenseCategory(const std::string &categoryName);

    int EditIncomeSource(const std::string &sourceName, const std::string &newSourceName);
    int EditExpenseCategory(const std::string &categoryName, const std::string &newCategoryName);

    int getIncomeCount() const;
    int getExpenseCount() const;

    void DisplayAnnualOverview(const ARRAY<int> &years);
    void DisplayAnnualIncomeBreakdown(const ARRAY<int> &years);
    void DisplayAnnualExpenseBreakdown(const ARRAY<int> &years);
};

extern TransactionManager manager;
