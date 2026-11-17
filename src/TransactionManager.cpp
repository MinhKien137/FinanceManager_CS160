#include "TransactionManager.h" 

TransactionManager::TransactionManager() : incomeCount(0), expenseCount(0) {
}

std::string TransactionManager::generateIncomeId() {
    return "INC_" + std::to_string(++incomeCount);
}

std::string TransactionManager::generateExpenseId() {
    return "EXP_" + std::to_string(++expenseCount);
}

void TransactionManager::initWallets(const std::string &walletName, long long initBalance, const std::tuple <int, int, int> &date) {
    Object obj;
    obj.name = walletName;
    obj.money = initBalance;
    obj.date = date;
    obj.type = 0;
    obj.key = hasher.Hash(walletName);
    walletsTree.ADD(obj);
}

bool TransactionManager::recordIncome(const std::tuple <int, int ,int> &date, long long amount, const std::string &walletName, const std::string &sourceName, const std::string &description) {
    if(walletsTree.get(hasher.Hash(walletName)).money == std::numeric_limits<long long>::min()) {
        return false; 
    }
    if(amount < 0) {
        return false; 
    }
    Object obj;

    obj.id = generateIncomeId();
    obj.name = sourceName;
    obj.money = amount;
    obj.date = date;
    obj.walletId = walletName;
    obj.SourceOrCategoryId = sourceName;
    obj.description = description;
    obj.type = 1;

    obj.key = hasher.Hash(walletName);
    walletsTree.ADD(obj);

    obj.key = hasher.Hash(sourceName);
    incomeTree.ADD(obj);

    allTransactionTree.ADD(obj);
    history.PushBack(obj);
    return true;
}

bool TransactionManager::recordExpense(const std::tuple <int, int ,int> &date, long long amount, const std::string &walletName, const std::string &categoryName, const std::string &description) {
    if(walletsTree.get(hasher.Hash(walletName)).money == std::numeric_limits<long long>::min()) {
        return false; 
    }
    if(amount < 0 || walletsTree.get(hasher.Hash(walletName)).money < amount) {
        return false; 
    }
    Object obj;
    
    obj.id = generateExpenseId();
    obj.name = categoryName;
    obj.money = -amount;
    obj.date = date;
    obj.walletId = walletName;
    obj.SourceOrCategoryId = categoryName;
    obj.description = description;
    obj.type = 2;

    obj.key = hasher.Hash(walletName);
    walletsTree.ADD(obj);

    obj.money = amount;
    obj.key = hasher.Hash(categoryName);
    expenseTree.ADD(obj);

    obj.money = -amount;
    allTransactionTree.ADD(obj);
    history.PushBack(obj);
    return true;
}

long long TransactionManager::getIncomeBySource(const std::string &sourceName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate) {
    return incomeTree.GetRange(hasher.Hash(sourceName), startDate, endDate);
}
    
long long TransactionManager::getExpenseByCategory(const std::string &categoryName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate) {
    return expenseTree.GetRange(hasher.Hash(categoryName), startDate, endDate);
}

long long TransactionManager::getWalletFlow(const std::string &walletName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate) {
    return walletsTree.GetRange(hasher.Hash(walletName), startDate, endDate);
}

long long TransactionManager::getTotalFlow(const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate) {
    return allTransactionTree.GetRange(startDate, endDate);
}

void TransactionManager::displayHistory() {
    // Added after UI is included
}
long long TransactionManager::getWalletBalance(const std::string &walletName) {
    return walletsTree.get(hasher.Hash(walletName)).money;
}

