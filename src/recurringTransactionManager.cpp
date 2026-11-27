#include "../include/recurringTransactionManager.h"

//AI08, AI10
recurringTransactionManager::recurringTransactionManager(TransactionManager &transactionManager)
    : transactionManager(transactionManager) {
}

bool recurringTransactionManager::addNewIncomeRecurring(const tp &startDate, const tp &endDate, long long amount, const std::string &sourceName, const std::string &walletName, const std::string &description) {
    if (amount < 0) {
        return false;
    }
    recurringIncomeTransaction.PushBack(RecurringRecord(startDate, endDate, amount, sourceName, hasher.Hash(sourceName), walletName, description));
    return true;
}

bool recurringTransactionManager::addNewExpenseRecurring(const tp &endDate, const tp &startDate, long long amount, const std::string &categoryName, const std::string &walletName, const std::string &description) {
    if (amount < 0) {
        return false;
    }
    recurringExpenseTransaction.PushBack(RecurringRecord(startDate, endDate, amount, categoryName, hasher.Hash(categoryName), walletName, description));
    return true;
}

void recurringTransactionManager::deleteRecurringIncome(RecurringDeque::NodePtr node) {
    recurringIncomeTransaction.deleteNode(node);
}

void recurringTransactionManager::deleteRecurringExpense(RecurringDeque::NodePtr node) {
    recurringExpenseTransaction.deleteNode(node);
}

bool recurringTransactionManager::deleteRecurringIncomeByUser(const std::string &walletName, const std::string &sourceName) {
    RecurringDeque::NodePtr currentNode = recurringIncomeTransaction.GetHead();
    while (currentNode) {
        RecurringDeque::NodePtr nextNode = recurringIncomeTransaction.GetNextNode(currentNode);
        if (currentNode->Val.key == hasher.Hash(sourceName) && currentNode->Val.walletName == walletName) {
            recurringIncomeTransaction.deleteNode(currentNode);
            return true;
        }
        currentNode = nextNode;
    }
    return false;
}

bool recurringTransactionManager::deleteRecurringExpenseByUser(const std::string &walletName, const std::string &categoryName) {
    RecurringDeque::NodePtr currentNode = recurringExpenseTransaction.GetHead();
    while (currentNode) {
        RecurringDeque::NodePtr nextNode = recurringExpenseTransaction.GetNextNode(currentNode);
        if (currentNode->Val.key == hasher.Hash(categoryName) && currentNode->Val.walletName == walletName) {
            recurringExpenseTransaction.deleteNode(currentNode);
            return true;
        }
        currentNode = nextNode;
    }
    return false;
}

bool recurringTransactionManager::checkRecurringIncome(RecurringDeque::NodePtr node, const tp &currentDate) {
    tp startDate  = node->Val.StartDate;
    tp endDate    = node->Val.EndDate;
    long long amount     = node->Val.amount;
    std::string sourceName  = node->Val.name;
    std::string walletName  = node->Val.walletName;   
    std::string description = node->Val.description; 
    int originDay = node->Val.originDay;             

    // Guard: rule hasn't started yet.
    if (DATE::compareDate(currentDate, startDate) == -1) {
        return false;
    }
    // Find the number of months between StartDate and LastDate.
    int lastYear  = std::get<0>(node->Val.LastDate);
    int lastMonth = std::get<1>(node->Val.LastDate);
    int startYear  = std::get<0>(startDate);
    int startMonth = std::get<1>(startDate);
    int doneMonths = (lastYear - startYear) * 12 + (lastMonth - startMonth);
    // If LastDate == StartDate, doneMonths == 0 means "first transaction not yet done".
    // We treat LastDate == StartDate as "nothing done" (k starts from 0).

    bool anyDone = false;
    int k = doneMonths; // next month offset to try

    // On the very first run doneMonths==0, so we start generating from k=0.
    if (doneMonths > 0) {
        k = doneMonths;
    } else {
        k = 0;
    }

    while (true) {
        tp txDate = DATE::AddMonths(startDate, k, originDay);

        if (DATE::compareDate(txDate, currentDate) > 0) break;

        if (endDate != std::make_tuple(0, 0, 0) && DATE::compareDate(txDate, endDate) > 0) {
            deleteRecurringIncome(node);
            return anyDone;
        }

        if (!transactionManager.recordIncome(txDate, amount, walletName, sourceName, description)) {
            return anyDone;
        }

        node->Val.LastDate = txDate; 

        Object obj = Object(txDate, sourceName, amount, walletName, description, 3);
        obj.key = hasher.Hash(walletName);
        recurringTransactionTree.ADD(obj);
        recurringHistory.PushBack(obj);

        obj.key = hasher.Hash(sourceName);
        recurringIncomeTree.ADD(obj);
        anyDone = true;
        ++k;
    }
    return anyDone;
}

bool recurringTransactionManager::checkRecurringExpense(RecurringDeque::NodePtr node, const tp &currentDate) {
    tp startDate  = node->Val.StartDate;
    tp endDate    = node->Val.EndDate;
    long long amount       = node->Val.amount;
    std::string categoryName = node->Val.name;
    std::string walletName   = node->Val.walletName;   
    std::string description  = node->Val.description; 
    int originDay  = node->Val.originDay;             

    if (DATE::compareDate(currentDate, startDate) == -1) {
        return false;
    }

    int lastYear   = std::get<0>(node->Val.LastDate);
    int lastMonth  = std::get<1>(node->Val.LastDate);
    int startYear  = std::get<0>(startDate);
    int startMonth = std::get<1>(startDate);
    int doneMonths = (lastYear - startYear) * 12 + (lastMonth - startMonth);

    int k = doneMonths;
    if (doneMonths == 0) k = 0;

    bool anyDone = false;
    while (true) {
        tp txDate = DATE::AddMonths(startDate, k, originDay); 

        if (DATE::compareDate(txDate, currentDate) > 0) break;

        if (endDate != std::make_tuple(0, 0, 0) && DATE::compareDate(txDate, endDate) > 0) {
            deleteRecurringExpense(node);
            return anyDone;
        }

        if (!transactionManager.recordExpense(txDate, amount, walletName, categoryName, description)) {
            return anyDone;
        }

        node->Val.LastDate = txDate; 

        Object obj = Object(txDate, categoryName, -amount, walletName, description, 4);
        obj.key = hasher.Hash(walletName);
        recurringTransactionTree.ADD(obj);
        recurringHistory.PushBack(obj);

        obj.money = amount;
        obj.key   = hasher.Hash(categoryName);
        recurringExpenseTree.ADD(obj);
        anyDone = true;
        ++k;
    }
    return anyDone;
}

bool recurringTransactionManager::checkAllIncomeTransaction(const tp &currentDate) {
    RecurringDeque::NodePtr currentNode = recurringIncomeTransaction.GetHead();
    while (currentNode) {
        RecurringDeque::NodePtr nextNode = recurringIncomeTransaction.GetNextNode(currentNode);
        checkRecurringIncome(currentNode, currentDate);
        currentNode = nextNode;
    }
    return true;
}

bool recurringTransactionManager::checkAllExpenseTransaction(const tp &currentDate) {
    RecurringDeque::NodePtr currentNode = recurringExpenseTransaction.GetHead();
    while (currentNode) {
        RecurringDeque::NodePtr nextNode = recurringExpenseTransaction.GetNextNode(currentNode);
        checkRecurringExpense(currentNode, currentDate);
        currentNode = nextNode;
    }
    return true;
}

long long recurringTransactionManager::getRecurringIncomeBySource(const std::string &sourceName, const tp &startDate, const tp &endDate) {
    return recurringIncomeTree.GetRange(hasher.Hash(sourceName), startDate, endDate);
}

long long recurringTransactionManager::getRecurringExpenseByCategory(const std::string &categoryName, const tp &startDate, const tp &endDate) {
    return recurringExpenseTree.GetRange(hasher.Hash(categoryName), startDate, endDate);
}

long long recurringTransactionManager::getTotalRecurringFlow(const tp &startDate, const tp &endDate) {
    return recurringTransactionTree.GetRange(startDate, endDate);
}

void recurringTransactionManager::displayHistory() {
    // Added after UI is included
}