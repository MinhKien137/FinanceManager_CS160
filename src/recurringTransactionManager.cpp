#include "recurringTransactionManager.h" 

bool recurringTransactionManager::addNewIncomeRecurring(std::tuple<int,int,int> &startDate, std::tuple<int,int,int> &endDate, std::tuple<int,int,int> currentDate, long long amount, std::string& sourceName, DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, string, std::tuple<int,int,int>>> &recurringIncomeTransaction){
    if(amount<0){
        return false;
    }
    recurringIncomeTransaction.PushBack(std::make_tuple(startDate, endDate, currentDate, amount, sourceName, hasher.hash(sourceName)));
    return true;
}

bool recurringTransactionManager::addNewExpenseRecurring(std::tuple<int,int,int> &startDate, std::tuple<int,int,int> &endDate, std::tuple<int,int,int> currentDate, long long amount, std::string& categoryName, DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, string, std::tuple<int,int,int>>> &recurringExpenseTransaction){
    if(amount<0){
        return false;
    }
    recurringExpenseTransaction.PushBack(std::make_tuple(startDate, endDate, currentDate, amount, categoryName, hasher.hash(categoryName)));
    return true;
}
void recurringTransactionManager::deleteRecurringIncome(DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, std::string, std::tuple<int,int,int>>>::Node* node, DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, string, std::tuple<int,int,int>>> &recurringIncomeTransaction){
    recurringIncomeTransaction.deleteNode(node);
}
void recurringTransactionManager::deleteRecurringExpense(DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long,std::string, std::tuple<int,int,int>>>::Node* node, DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, string, std::tuple<int,int,int>>> &recurringExpenseTransaction){
    recurringExpenseTransaction.deleteNode(node);
}
bool recurringTransactionManager::checkRecurringIncome(std::string &walletName,DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long,std::string, std::tuple<int,int,int>>>::Node* node, std::tuple<int,int,int> &currentDate, DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, string, std::tuple<int,int,int>>> &recurringIncomeTransaction, string &description){
    std::tuple<int, int, int> previousTransactionDate = std::get<2>(node->Val);
    std::tuple<int, int, int> startDate = std::get<0>(node->Val);
    std::tuple<int,int,int> endDate = std::get<1>(node->Val);
    long long amount = std::get<3>(node->Val);
    std::string sourceName = std::get<4>(node->Val);
    if(!DATE::longerOneMonth(currentDate,previousTransactionDate)){
        return false;
    }
    if(DATE::compareDate(currentDate,startDate)==-1){
            return false;
    }
    while(DATE::longerOneMonth(currentDate,previousTransactionDate)){
        previousTransactionDate = DATE::NextMonth(previousTransactionDate);
        
        if(endDate != std::make_tuple(0,0,0) && DATE::compareDate(endDate,previousTransactionDate)== -1){
            deleteRecurringIncome(node,recurringIncomeTransaction);
            return false;
        }
        std::get<2>(node->Val) = previousTransactionDate;
        Object obj = Object(previousTransactionDate,sourceName, amount, walletName, description, 3);
        obj.key = hasher.Hash(walletName);
        walletsTree.ADD(obj);

        recurringTransactionTree.ADD(obj);
        history.PushBack(obj);

        obj.money = amount;
        obj.key = hasher.Hash(sourceName);
        recurringIncomeTree.ADD(obj); 
    }
    return true;
}
bool recurringTransactionManager::checkRecurringExpense(std::string &walletName,DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, std::string, std::tuple<int,int,int>>>::Node* node, std::tuple<int,int,int> &currentDate, DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, string, std::tuple<int,int,int>>> &recurringExpenseTransaction, string &description){
    std::tuple<int, int, int> previousTransactionDate = std::get<2>(node->Val);
    std::tuple<int, int, int> startDate = std::get<0>(node->Val);
    std::tuple<int,int,int> endDate = std::get<1>(node->Val);
    long long amount = std::get<3>(node->Val);
    std::string categoryName = std::get<4>(node->Val);
    if(!DATE::longerOneMonth(currentDate,previousTransactionDate)){
        return false;
    }
    if(DATE::compareDate(currentDate,startDate)==-1){
        return false;
    }
    while(DATE::longerOneMonth(currentDate,previousTransactionDate)){
        previousTransactionDate = DATE::NextMonth(previousTransactionDate);
       
        if(endDate != std::make_tuple(0,0,0) && DATE::compareDate(endDate,previousTransactionDate)== -1){
            deleteRecurringExpense(node, recurringExpenseTransaction);
            return false;
        }
        if(walletsTree.std::get(hasher.Hash(walletName)).money < amount) {
            return false; 
        }
        std::get<2>(node->Val) = previousTransactionDate;
        Object obj = Object(date, categoryName, -amount, walletName, description, 4);

        obj.key = hasher.Hash(walletName);
        walletsTree.ADD(obj);
        recurringTransactionTree.ADD(obj);
        history.PushBack(obj);

        obj.money = amount;
        obj.key = hasher.Hash(categoryName);
        recurringExpenseTree.ADD(obj); 
    }
    return true;
}
bool recurringTransactionManager::checkAllIncomeTransaction(std::string &walletName, std::tuple<int,int,int> &currentDate, DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long,std::string, std::tuple<int,int,int>>> &recurringIncomeTransaction, std::string &description){
    auto* currentNode = recurringIncomeTransaction.GetHead();
    while(currentNode){
        auto* nextNode = recurringIncomeTransaction.GetNextNode(currentNode);
        checkRecurringIncome(walletName, currentNode, currentDate, recurringIncomeTransaction, description);
        currentNode = nextNode;
    }
    return true;
}

bool recurringTransactionManager::checkAllExpenseTransaction(std::string &walletName, std::tuple<int,int,int> &currentDate, DEQUE<std::tuple<std::tuple<int,int,int>, std::tuple<int,int,int>, std::tuple<int,int,int>, long long, std::string, std::tuple<int,int,int>>> &recurringExpenseTransaction, std::string &description){
    auto* currentNode = recurringExpenseTransaction.GetHead();
    while(currentNode){
        auto* nextNode = recurringExpenseTransaction.GetNextNode(currentNode);
        checkRecurringExpense(walletName, currentNode, currentDate, recurringExpenseTransaction, description);
        currentNode = nextNode;
    }
    return true;
}
long long recurringTransactionManager::getRecurringIncomeTransactionBySource(std::string &sourceName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate){
    return recurringIncomeTree.GetRange(hasher.Hash(sourceName), startDate, endDate);
}
long long recurringTransactionManager::getRecurringExpenseTransactionByCategory(std::string &categoryName, const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate){
    return recurringExpenseTree.GetRange(hasher.Hash(categoryName),startDate,endDate);
}
long long recurringTransactionManager::getTotalRecurringTransaction(const std::tuple <int, int, int> &startDate, const std::tuple <int, int, int> &endDate) {
    return recurringTransactionTree.GetRange(startDate, endDate);
}

void recurringTransactionManager::displayHistory(DEQUE<Object>& recurringHistory){
    //after UI include
}
