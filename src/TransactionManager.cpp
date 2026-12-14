#include "../include/TransactionManager.h"

#include <iostream>
#include <iomanip>
#include <sstream>

TransactionManager::TransactionManager() : incomeCount(0), expenseCount(0) {};

std::string format(const std::string &str, size_t maxLen){
    if(str.empty()) {
        return "N/A";
    }
    if(str.length() > maxLen) {
        return (maxLen <= 3 ) ? str.substr(0, maxLen) : str.substr(0, maxLen - 3) + "...";
    }
    return str;

}

std::string formatDate(const tp &date) {
    std::ostringstream oss;
    oss << std::setw(4) << std::setfill('0') << std::get<0>(date) << "-"
        << std::setw(2) << std::setfill('0') << std::get<1>(date) << "-"
        << std::setw(2) << std::setfill('0') << std::get<2>(date);
    return oss.str();
}

bool TransactionManager::initWallets(const std::string &walletName, long long initBalance, const tp &date) {
    if (walletName == "ALL" || walletName == "NOVALUE") {
        return false;
    }

    Object obj = Object(date, INITIAL_BALANCE_NAME, initBalance, walletName, "", 0);
    if(walletName.empty()) {
        return false; // Wallet name cannot be empty
    }
    if(initBalance > MAX_MONEY || initBalance < -MAX_MONEY) {
        return false; // Opening balance out of the allowed range
    }
    if(walletsTree.get(obj.WalletKey).type != -1) {
        return false; // Wallet already exists
    }
    if(walletName == "ALL") {
        return false; // Cannot use reserved name
    }
    Object walletEntry = obj;
    walletEntry.name = walletName;
    walletsTree.ADD(walletEntry, walletEntry.WalletKey);
    if(initBalance != 0) {
        allTransactionTree.ADD(obj);
        if (initBalance > 0) incomeTree.ADD(obj, obj.SourceKey);
        else expenseTree.ADD(obj, obj.SourceKey);
    }
    history.PushBack(obj);
    return true;
}

bool TransactionManager::recordIncome(const tp &date, long long amount, const std::string &walletName, const std::string &sourceName, const std::string &description) {
        if (walletName == "ALL" || walletName == "NOVALUE" || sourceName == "ALL" || sourceName == "NOVALUE" || sourceName == INITIAL_BALANCE_NAME) {
        return false;
    }
    Object wallet = walletsTree.get(hasher.Hash(walletName));
    if(wallet.type == -1) {
        return false;
    }
    if(amount <= 0 || amount > MAX_MONEY) {
        return false;
    }
    if(wallet.money > MAX_BALANCE - amount) {
        return false; // balance would exceed the allowed range
    }
    if(sourceName.empty()) {
        return false;
    }
    Object obj = Object(date, sourceName, amount, walletName, description, 1);

    incomeCount++;

    walletsTree.ADD(obj, obj.WalletKey);
    allTransactionTree.ADD(obj);
    history.PushBack(obj);

    incomeTree.ADD(obj, obj.SourceKey);
    return true;
}

bool TransactionManager::recordExpense(const tp &date, long long amount, const std::string &walletName, const std::string &categoryName, const std::string &description) {
    if (walletName == "ALL" || walletName == "NOVALUE" || categoryName == "ALL" || categoryName == "NOVALUE" || categoryName == INITIAL_BALANCE_NAME) {
        return false;
    }
    Object wallet = walletsTree.get(hasher.Hash(walletName));
    if(wallet.type == -1) {
        return false; 
    }
    if(amount <= 0 || amount > MAX_MONEY) {
        return false; 
    }
    if(wallet.money < -MAX_BALANCE + amount) {
        return false; // balance would go below the allowed range
    }
    if (categoryName.empty()) {
        return false;
    }
    Object obj = Object(date, categoryName, -amount, walletName, description, 2);

    expenseCount++;

    walletsTree.ADD(obj, obj.WalletKey);
    allTransactionTree.ADD(obj);
    history.PushBack(obj);

    expenseTree.ADD(obj, obj.SourceKey);
    return true;
}

long long TransactionManager::getIncomeBySource(const std::string &sourceName, const tp &startDate, const tp &endDate) {
    if(DATE::compareDate(startDate, endDate) > 0) {
        return 0ll;
    }
    if(sourceName.empty() || sourceName == Trash().name || incomeTree.get(hasher.Hash(sourceName)).type == -1) {
        return 0ll; 
    }
    return incomeTree.GetRange(hasher.Hash(sourceName), startDate, endDate, 1);
}
    
long long TransactionManager::getExpenseByCategory(const std::string &categoryName, const tp &startDate, const tp &endDate) {
    if(DATE::compareDate(startDate, endDate) > 0) {
        return 0ll;
    }
    if(categoryName.empty() || categoryName == Trash().name || expenseTree.get(hasher.Hash(categoryName)).type == -1) {
        return 0ll;
    }
    return expenseTree.GetRange(hasher.Hash(categoryName), startDate, endDate, 0);
}

long long TransactionManager::getTransactionByWallet(const std::string &walletName, const tp &startDate, const tp &endDate,const bool &type) {
    if(DATE::compareDate(startDate, endDate) > 0) {
        return 0ll;
    }
    return walletsTree.GetRange(hasher.Hash(walletName), startDate, endDate, type); // type = 1 -> income, type = 0 -> expense
}

long long TransactionManager::getNetBalanceByWallet(const std::string &walletName, const tp &startDate, const tp &endDate) {
    if(DATE::compareDate(startDate, endDate) > 0) {
        return 0ll;
    }
    return walletsTree.GetRange(hasher.Hash(walletName), startDate, endDate, 1) - walletsTree.GetRange(hasher.Hash(walletName), startDate, endDate, 0);
}

long long TransactionManager::getTotalIncome(const tp &startDate, const tp &endDate) {
    if(DATE::compareDate(startDate, endDate) > 0) {
        return 0ll;
    }
    return allTransactionTree.GetRange(startDate, endDate, 1);
}

long long TransactionManager::getTotalExpense(const tp &startDate, const tp &endDate) {
    if(DATE::compareDate(startDate, endDate) > 0) {
        return 0ll;
    }
    return allTransactionTree.GetRange(startDate, endDate, 0);
}

long long TransactionManager::getTotalFlow(const tp &startDate, const tp &endDate) {
    if(DATE::compareDate(startDate, endDate) > 0) {
        return 0ll;
    }
    return allTransactionTree.GetRange(startDate, endDate, 1) - allTransactionTree.GetRange(startDate, endDate, 0);
}

long long TransactionManager::getTotalBalanceWallets(const std::string &WalletName) {
    DEQUE<Object> List;
    walletsTree.GetAll(List);
    long long total = 0;
    DEQUE<Object>::NodePtr node = List.GetHead();
    tp CurrenKey = hasher.Hash(WalletName);
    bool ALL = (WalletName == "ALL");

    while(node != nullptr) {
        if (ALL || node->Val.WalletKey == CurrenKey) {
            total += node->Val.money;
        }
        node = List.GetNextNode(node);
    }
    return total;
}

void TransactionManager::displayHistory(const std::string &walletName, const tp &startDate, const tp &endDate) {
    if(DATE::compareDate(startDate, endDate) > 0) {
        std::cout << "Invalid date range" << std::endl;
        return;
    }
    std::string doubleLine(100, '=');
    std::string Line = "----+------------+---------+--------------+-------------------+-----------------+-----------------";
    std::cout << doubleLine << "\n";
    std::cout << "TRANSACTION HISTORY FROM " << formatDate(startDate) << " to " << formatDate(endDate) << "\n";
    std::cout << doubleLine << "\n";
    if(history.IsEmpty()) {
        std::cout << " No transactions recorded yet." << std::endl;
        std::cout << doubleLine << "\n";
        return;
    }
    std::cout << doubleLine << "\n";
    std::cout << "No. | Date       | Type    | Wallet       | Source / Category |          Amount | Note\n";
    std::cout << Line << "\n";
    int count = 0,init = 0;
    DEQUE<Object>::NodePtr node = history.GetTail();
    while(node != nullptr) {
        if(node->Val.name != Trash().name && node->Val.walletId == walletName && DATE::compareDate(node->Val.date, startDate) >= 0 && DATE::compareDate(node->Val.date, endDate) <= 0) {
            count++;
            std::string type, Date = formatDate(node->Val.date);
            if(node->Val.type == 1) {
                type = "Income";
            } else if(node->Val.type == 2) {
                type = "Expense";
            } else {
                type = "Wallet";
                init++;
            }
            std::cout << std::right << std::setw(3) << count << " | "
                  << std::left << std::setw(10) << Date << " | "
                  << std::left << std::setw(7) << type << " | "
                  << std::left << std::setw(12) << format(node->Val.walletId, 12) << " | "
                  << std::left << std::setw(17) << format(node->Val.name, 17) << " | "
                  << std::right << std::setw(15) << std::showpos << node->Val.money << std::noshowpos << " | "
                  << format(node->Val.description, 15) << "\n";
        }
        node = history.GetPrevNode(node);
    }
    long long exp = getTransactionByWallet(walletName, startDate, endDate, false);
    std::cout << doubleLine << "\n";
    std::cout << "Summary: " << count << " record(s) | Income: " << std::showpos << getTransactionByWallet(walletName, startDate, endDate, true) << std::noshowpos
              << " | Expense: " << std::showpos << (exp > 0 ? -exp : 0) << std::noshowpos
              << " | Net Flow: " << std::showpos << getNetBalanceByWallet(walletName, startDate, endDate) << std::noshowpos << " | Init: " << init << std::noshowpos << "\n";
    std::cout << doubleLine << "\n";
}

long long TransactionManager::getWalletBalance(const std::string &walletName) {
    Object obj = walletsTree.get(hasher.Hash(walletName));
    if(obj.type == -1) {
        return std::numeric_limits<long long>::min();
    }
    return obj.money;
}

bool TransactionManager::DeleteWallet(const std::string &walletName){
    if(walletsTree.get(hasher.Hash(walletName)).type == -1) {
        return false; 
    }

    walletsTree.DeleteNode(hasher.Hash(walletName));
    DEQUE<Object>::NodePtr node = history.GetHead();
    while(node != nullptr) {
        DEQUE<Object>::NodePtr next = history.GetNextNode(node);
        if(node->Val.walletId == walletName) {
            if(node->Val.type == 1) {
                allTransactionTree.REMOVE(node->Val);
                incomeTree.RemoveTransaction(node->Val.SourceKey, node->Val);
                incomeCount--;
            } 
            else if(node->Val.type == 2) {
                allTransactionTree.REMOVE(node->Val);
                expenseTree.RemoveTransaction(node->Val.SourceKey, node->Val);
                expenseCount--;
            }
            else if(node->Val.type == 0 && node->Val.money !=0) {
                allTransactionTree.REMOVE(node->Val);
                if (node->Val.money > 0) incomeTree.RemoveTransaction(node->Val.SourceKey, node->Val);
                else expenseTree.RemoveTransaction(node->Val.SourceKey, node->Val);
            }
            history.deleteNode(node);
        }
        node = next;
    }
    return true;
}

int TransactionManager::EditWallet(const std::string &walletName, const std::string &newWalletName, const std::string &newDescription){
    if(walletName.empty()) {
        return 1; // Wallet name cannot be empty
    }

    if(walletsTree.get(hasher.Hash(walletName)).type == -1) {
        return 2; // Wallet does not exist
    }

    if(newWalletName.empty() || newWalletName == walletName) {
        DEQUE<Object>::NodePtr node = history.GetHead();
        while(node != nullptr) {
            if(node->Val.walletId == walletName && node->Val.type == 0) {
                node->Val.description = newDescription;
            }
            node = history.GetNextNode(node);
        }
        walletsTree.UpdateInfo(hasher.Hash(walletName), newDescription);
        return 3; //Change description only
    }
    
    if(walletsTree.get(hasher.Hash(newWalletName)).type != -1) {
        return 4; // New wallet name already exists
    }

    if(newWalletName == "ALL" || walletName == "ALL" || newWalletName == "NOVALUE" || walletName == "NOVALUE") {
        return 5; // Cannot use reserved name
    }
    
    walletsTree.DeleteNode(hasher.Hash(walletName));

    tp NewKey = hasher.Hash(newWalletName);
    DEQUE<Object>::NodePtr node = history.GetHead();
    while (node != nullptr) {
        if (node->Val.name == Trash().name) {
            DEQUE<Object>::NodePtr tmp = history.GetNextNode(node);
            history.deleteNode(node);
            node = tmp;
            continue;
        }

        if (node->Val.walletId == walletName) {
            node->Val.walletId = newWalletName;
            node->Val.WalletKey = NewKey;
             if (node->Val.type == 0) {
                node->Val.description = newDescription;
            }
            Object walletEntry = node->Val;
            if (walletEntry.type == 0) walletEntry.name = newWalletName;
            walletsTree.ADD(walletEntry, walletEntry.WalletKey);
        }
        node = history.GetNextNode(node);
    }
    
    return 0; // Edit successfully
}   

bool TransactionManager::addIncomeSource(const std::string &sourceName, const std::string &description, const tp &date) {
    if(sourceName.empty()) {
        return false; 
    }

    if(incomeTree.get(hasher.Hash(sourceName)).type != -1) {
        return false; 
    }

    if(sourceName == Trash().name) {
        return false; // Cannot use reserved name
    }

    Object obj = Object(date, sourceName, 0, "", description, 1);
    incomeTree.ADD(obj, obj.SourceKey);
    return true;
}

bool TransactionManager::addExpenseCategory(const std::string &categoryName, const std::string &description, const tp &date) {
    if(categoryName.empty()) {
        return false; 
    }
    if(expenseTree.get(hasher.Hash(categoryName)).type != -1) {
        return false; 
    }

    if(categoryName == Trash().name) {
        return false; // Cannot use reserved name
    }

    Object obj = Object(date, categoryName, 0, "", description, 2);
    expenseTree.ADD(obj, obj.SourceKey);
    return true;
}

bool TransactionManager::DeleteIncomeSource(const std::string &sourceName) {
    if (sourceName == INITIAL_BALANCE_NAME) {
        return false;
    }
    if(incomeTree.get(hasher.Hash(sourceName)).type == -1) {
        return false; 
    }
    if(sourceName.empty() || sourceName == Trash().name) {
        return false; 
    }
    incomeTree.DeleteNode(hasher.Hash(sourceName));
    DEQUE<Object>::NodePtr node = history.GetHead();
    while(node != nullptr) {
        DEQUE<Object>::NodePtr nxt = history.GetNextNode(node);
        if(node->Val.name == sourceName && node->Val.type == 1) {
            allTransactionTree.REMOVE(node->Val);
            walletsTree.RemoveTransaction(hasher.Hash(node->Val.walletId), node->Val);
            history.deleteNode(node);
            --incomeCount;
        }
        node = nxt;
    }
    
    return true;
}

bool TransactionManager::DeleteExpenseCategory(const std::string &categoryName) {
    if (categoryName == INITIAL_BALANCE_NAME) {
        return false;
    }
    if(expenseTree.get(hasher.Hash(categoryName)).type == -1) {
        return false; 
    }
    if(categoryName.empty() || categoryName == Trash().name) {
        return false; 
    }
    expenseTree.DeleteNode(hasher.Hash(categoryName));
    DEQUE<Object>::NodePtr node = history.GetHead();
    while(node != nullptr) {
        DEQUE<Object>::NodePtr nxt = history.GetNextNode(node);
        if(node->Val.name == categoryName && node->Val.type == 2) {
            allTransactionTree.REMOVE(node->Val);
            walletsTree.RemoveTransaction(hasher.Hash(node->Val.walletId), node->Val);
            history.deleteNode(node);
            --expenseCount;
        }
        node = nxt;
    }
    return true;
}

int TransactionManager::EditIncomeSource(const std::string &sourceName, const std::string &newSourceName) {
    if(sourceName.empty()) {
        return 1; 
    }

    if(incomeTree.get(hasher.Hash(sourceName)).type == -1) {
        return 2; 
    }

    if(newSourceName.empty() || newSourceName == sourceName) {
        return 3; 
    }
    
    if(incomeTree.get(hasher.Hash(newSourceName)).type != -1) {
        return 4; 
    }

    if(newSourceName == Trash().name || sourceName == Trash().name) {
        return 5;
    }
    
    tp OldKey = hasher.Hash(sourceName);
    Object old = incomeTree.get(OldKey);
    incomeTree.DeleteNode(OldKey);

    bool rebuild = false;
    DEQUE<Object>::NodePtr node = history.GetHead();
    tp NewKey = hasher.Hash(newSourceName);

    while(node != nullptr) {
        if(node->Val.name == sourceName && node->Val.type == 1) {
            node->Val.name = newSourceName;
            node->Val.SourceKey = NewKey;
            incomeTree.ADD(node->Val, node->Val.SourceKey);
            rebuild = true;
        }
        node = history.GetNextNode(node);
    }
    if(rebuild){
        incomeTree.UpdateInfo(NewKey, old.description);
    }
    else {
        old.name = newSourceName;
        old.SourceKey = NewKey;
        incomeTree.ADD(old, old.SourceKey);
    }

    return 0; // Edit successfully
}

int TransactionManager::EditExpenseCategory(const std::string &categoryName, const std::string &newCategoryName) {
    if(categoryName.empty()) {
        return 1; 
    }

    if(expenseTree.get(hasher.Hash(categoryName)).type == -1) {
        return 2; 
    }

    if(newCategoryName.empty() || newCategoryName == categoryName) {
        return 3; 
    }
    
    if(expenseTree.get(hasher.Hash(newCategoryName)).type != -1) {
        return 4; 
    }

    if(newCategoryName == Trash().name || categoryName == Trash().name) {
        return 5; 
    }
    
    tp OldKey = hasher.Hash(categoryName);
    Object old = expenseTree.get(OldKey);
    expenseTree.DeleteNode(OldKey);

    bool rebuild = false;
    DEQUE<Object>::NodePtr node = history.GetHead();
    tp NewKey = hasher.Hash(newCategoryName);

    while(node != nullptr) {
        if(node->Val.name == categoryName && node->Val.type == 2) {
            node->Val.name = newCategoryName;
            node->Val.SourceKey = NewKey;
            expenseTree.ADD(node->Val, node->Val.SourceKey);
            rebuild = true;
        }
        node = history.GetNextNode(node);
    }

    if(rebuild) { 
        expenseTree.UpdateInfo(NewKey, old.description);
    }
    else{
        old.name = newCategoryName;
        old.SourceKey = NewKey;
        expenseTree.ADD(old, old.SourceKey);
    }

    return 0; // Edit successfully
}

int TransactionManager::getIncomeCount() const {
    return incomeCount;
}

int TransactionManager::getExpenseCount() const {
    return expenseCount;
}

void TransactionManager::DisplayAnnualOverview(const ARRAY<int> &years) {
    int n = years.Size();
    if(n <= 0) {
        std::cout << "No years provided for overview." << std::endl;
        return;
    }
    std::cout << "ANNUAL OVERVIEW\n";
    std::cout << "Year | Total Income | Total Expense | Net Flow\n";
    std::cout << "---------------------------------------------\n";
    for(int i = 0; i < n; ++i) {
        tp startDate = std::make_tuple(years[i], 1, 1);
        tp endDate = std::make_tuple(years[i], 12, 31);
        long long totalIncome = getTotalIncome(startDate, endDate);
        long long totalExpense = getTotalExpense(startDate, endDate);
        long long netFlow = totalIncome - totalExpense;
        std::cout << years[i] << " | " << std::showpos << totalIncome << std::noshowpos
                  << " | " << std::showpos << totalExpense << std::noshowpos
                  << " | " << std::showpos << netFlow << std::noshowpos << "\n";
    }
}

void TransactionManager::DisplayAnnualIncomeBreakdown(const ARRAY<int> &years) {
    int n = years.Size();
    if(n <= 0) {
        std::cout << "No years provided for income breakdown." << std::endl;
        return;
    }

    std::cout << "ANNUAL INCOME BREAKDOWN\n";

    DEQUE<Object> List;
    incomeTree.GetAll(List);

    if(List.IsEmpty()) {
        std::cout << "No income sources available for breakdown." << std::endl;
        return;
    }

    std::cout << std::left << std::setw(25) << "Income Source" << std::right << std::setw(20) << "Total Income" << "\n";
    std::cout << "---------------------------------------------\n";
    
    long long incomeTotal = 0;
    int cnt = 0;

    DEQUE<Object>::NodePtr node = List.GetHead();

    while(node != nullptr){
        Object obj = node->Val;
    
        long long total = 0;

        for(int i=0; i<n; ++i){
            tp startDate = std::make_tuple(years[i], 1, 1);
            tp endDate = std::make_tuple(years[i], 12, 31);
            total += incomeTree.GetRange(obj.SourceKey, startDate, endDate, 1);
        }

        if(total > 0){
            std::cout << std::left << std::setw(25) << format(obj.name, 25) << std::right << std::setw(20) << std::showpos << total << std::noshowpos << "\n";
            incomeTotal += total;
            cnt++;
        }

        node = List.GetNextNode(node);
    }

    std::cout << "---------------------------------------------\n";
    std::cout << std::left << std::setw(25) << "Total" << std::right << std::setw(20) << std::showpos << incomeTotal << std::noshowpos << "\n";

    if(cnt ==  0){
        std::cout << "No income records found in selected years." << std::endl;
    }
}

void TransactionManager::DisplayAnnualExpenseBreakdown(const ARRAY<int> &years) {
    int n = years.Size();
    if(n <= 0) {
        std::cout << "No years provided for expense breakdown." << std::endl;
        return;
    }

    std::cout << "ANNUAL EXPENSE BREAKDOWN\n";

    DEQUE<Object> List;
    expenseTree.GetAll(List);

    if(List.IsEmpty()) {
        std::cout << "No expense categories available for breakdown." << std::endl;
        return;
    }

    std::cout << std::left << std::setw(25) << "Expense Category" << std::right << std::setw(20) << "Total Expense" << "\n";
    std::cout << "---------------------------------------------\n";
    
    long long expenseTotal = 0;
    int cnt = 0;

    DEQUE<Object>::NodePtr node = List.GetHead();

    while(node != nullptr){
        Object obj = node->Val;

        long long total = 0;

        for(int i=0; i<n; ++i){
            tp startDate = std::make_tuple(years[i], 1, 1);
            tp endDate = std::make_tuple(years[i], 12, 31);
            total += expenseTree.GetRange(obj.SourceKey, startDate, endDate, 0);
        }

        if(total > 0){
            std::cout << std::left << std::setw(25) << format(obj.name, 25) << std::right << std::setw(20) << std::showpos << total << std::noshowpos << "\n";
            expenseTotal += total;
            cnt++;
        }

        node = List.GetNextNode(node);
    }

    std::cout << "---------------------------------------------\n";
    std::cout << std::left << std::setw(25) << "Total" << std::right << std::setw(20) << std::showpos << expenseTotal << std::noshowpos << "\n";

    if(cnt ==  0){
        std::cout << "No expense records found in selected years." << std::endl;
    }
}