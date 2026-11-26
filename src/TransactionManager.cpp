#include "TransactionManager.h"

TransactionManager::TransactionManager() : incomeCount(0), expenseCount(0) {};

bool TransactionManager::initWallets(const std::string &walletName, long long initBalance, const tp &date) {
    Object obj = Object(date, walletName, initBalance, walletName, "", 0);
    if(walletsTree.get(hasher.Hash(walletName)).money != std::numeric_limits<long long>::min()) {
        return false; // Wallet already exists
    }
    if(initBalance < 0) {
        return false; 
    }
    walletsTree.ADD(obj);
    allTransactionTree.ADD(obj);
    history.PushBack(obj);
    return true;
}

bool TransactionManager::recordIncome(const tp &date, long long amount, const std::string &walletName, const std::string &sourceName, const std::string &description) {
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

bool TransactionManager::recordExpense(const tp &date, long long amount, const std::string &walletName, const std::string &categoryName, const std::string &description) {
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

long long TransactionManager::getIncomeBySource(const std::string &sourceName, const tp &startDate, const tp &endDate) {
    return incomeTree.GetRange(hasher.Hash(sourceName), startDate, endDate, 1);
}
    
long long TransactionManager::getExpenseByCategory(const std::string &categoryName, const tp &startDate, const tp &endDate) {
    return expenseTree.GetRange(hasher.Hash(categoryName), startDate, endDate, 0);
}

long long TransactionManager::getTransactionByWallet(const std::string &walletName, const tp &startDate, const tp &endDate,const bool &type) {
    return walletsTree.GetRange(hasher.Hash(walletName), startDate, endDate, type); // type = 1 -> income, type = 0 -> expense
}

long long TransactionManager::getNetBlanceByWallet(const std::string &walletName, const tp &startDate, const tp &endDate) {
    return walletsTree.GetRange(hasher.Hash(walletName), startDate, endDate, 1) - walletsTree.GetRange(hasher.Hash(walletName), startDate, endDate, 0);
}

long long TransactionManager::getTotalIncome(const tp &startDate, const tp &endDate) {
    return allTransactionTree.GetRange(startDate, endDate, 1);
}

long long TransactionManager::getTotalExpense(const tp &startDate, const tp &endDate) {
    return allTransactionTree.GetRange(startDate, endDate, 0);
}

long long TransactionManager::getTotalFlow(const tp &startDate, const tp &endDate) {
    return allTransactionTree.GetRange(startDate, endDate, 1) - allTransactionTree.GetRange(startDate, endDate, 0);
}

void TransactionManager::displayHistory() {
    // Added after UI is included
}

long long TransactionManager::getWalletBalance(const std::string &walletName) {
    return walletsTree.get(hasher.Hash(walletName)).money;
}

bool TransactionManager::DeleteWallet(const std::string &walletName){
    if(walletsTree.get(hasher.Hash(walletName)).money == std::numeric_limits<long long>::min()) {
        return false; 
    }
    walletsTree.DeleteNode(hasher.Hash(walletName));
    return true;
}

int TransactionManager::EditWallet(const std::string &walletName, const std::string &newWalletName, const std::string &newDescription){
    if(walletsTree.get(hasher.Hash(walletName)).money == std::numeric_limits<long long>::min()) {
        return 1; // Wallet does not exist
    }
    if(walletsTree.get(hasher.Hash(newWalletName)).money != std::numeric_limits<long long>::min()) {
        return 2; // New wallet name already exists
    }
    if(newWalletName.empty()) {
       DEQUE<Object>::NodePtr node = history.GetHead();
        while(node != nullptr) {
            if(node->Val.walletName == walletName) {
                node->Val.description = newDescription;
            }
            node = history.GetNextNode(node);
        }
        return 3; //Change description only
    }
    
    Object old = walletsTree.get(hasher.Hash(walletName));
    Object newObj = Object(old.date, newWalletName, old.money, newWalletName, newDescription, old.type)
    DeleteWallet(walletName);
    DEQUE<Object>::NodePtr node = history.GetHead();
    while(node != nullptr) {
        if(node->Val.walletName == walletName) {
            node->Val.walletName = newWalletName;
            node->Val.description = newDescription;
        }
        node = history.GetNextNode(node);
    }
    // Edit name by deleting node and adding new node with new name, add later
    return 0; // Edit successfully
}   





