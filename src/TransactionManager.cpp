#include "TransactionManager.h"

TransactionManager::TransactionManager() : incomeCount(0), expenseCount(0) {
}

void TransactionManager::initWallets(const std::string &walletName, long long initBalance, const std::tuple <int, int, int> &date) {
    Object obj = Object(date, walletName, initBalance, walletName, "", 0);
    if(walletsTree.get(hasher.Hash(walletName)).money != std::numeric_limits<long long>::min()) {
        return false; // Wallet already exists, do not initialize again
    }
    walletsTree.ADD(obj);
    allTransactionTree.ADD(obj);
    history.PushBack(obj);
    return true;
}

bool TransactionManager::recordIncome(const std::tuple <int, int ,int> &date, long long amount, const std::string &walletName, const std::string &sourceName, const std::string &description) {
    if(walletsTree.get(hasher.Hash(walletName)).money == std::numeric_limits<long long>::min()) {
        return false; 
    }
    if(amount <= 0) {
        return false; 
    }
    Object obj = Object(date, sourceName, amount, walletName, description, 1);

    incomeCount++;

    obj.key = hasher.Hash(walletName);
    walletsTree.ADD(obj);
    allTransactionTree.ADD(obj);
    history.PushBack(obj);

    obj.key = hasher.Hash(sourceName);
    incomeTree.ADD(obj);
    return true;
}

bool TransactionManager::recordExpense(const std::tuple <int, int ,int> &date, long long amount, const std::string &walletName, const std::string &categoryName, const std::string &description) {
    if(walletsTree.get(hasher.Hash(walletName)).money == std::numeric_limits<long long>::min()) {
        return false; 
    }
    if(amount <= 0 || walletsTree.get(hasher.Hash(walletName)).money < amount) {
        return false; 
    }
    Object obj = Object(date, categoryName, -amount, walletName, description, 2);

    expenseCount++;

    obj.key = hasher.Hash(walletName);
    walletsTree.ADD(obj);
    allTransactionTree.ADD(obj);
    history.PushBack(obj);

    obj.key = hasher.Hash(categoryName);
    expenseTree.ADD(obj);    
    return true;
}

long long TransactionManager::getIncomeBySource(const std::string &sourceName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate) {
    return incomeTree.GetRange(hasher.Hash(sourceName), startDate, endDate, 1);
}
    
long long TransactionManager::getExpenseByCategory(const std::string &categoryName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate) {
    return expenseTree.GetRange(hasher.Hash(categoryName), startDate, endDate, 0);
}

long long TransactionManager::getTransactionByWallet(const std::string &walletName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate,const bool &type) {
    return walletsTree.GetRange(hasher.Hash(walletName), startDate, endDate, type); // type = 1 -> income, type = 0 -> expense
}

long long TransactionManager::getNetBlanceByWallet(const std::string &walletName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate) {
    return walletsTree.GetRange(hasher.Hash(walletName), startDate, endDate, 1) - walletsTree.GetRange(hasher.Hash(walletName), startDate, endDate, 0);
}

long long TransactionManager::getTotalIncome(const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate) {
    return allTransactionTree.GetRange(startDate, endDate, 1);
}

long long TransactionManager::getTotalExpense(const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate) {
    return allTransactionTree.GetRange(startDate, endDate, 0);
}

long long TransactionManager::getTotalFlow(const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate) {
    return allTransactionTree.GetRange(startDate, endDate, 1) - allTransactionTree.GetRange(startDate, endDate, 0);
}

void TransactionManager::displayHistory() {
    // Added after UI is included
}




