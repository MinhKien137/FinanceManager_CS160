#include "../include/recurringTransactionManager.h"

//AI08
recurringTransactionManager::recurringTransactionManager(TransactionManager &transactionManager)
    : transactionManager(transactionManager) {
}

bool recurringTransactionManager::addNewIncomeRecurring(const tripleTuple &startDate, const tripleTuple &endDate, const tripleTuple &currentDate, long long amount, const std::string &sourceName) {
    if (amount < 0) {
        return false;
    }
    recurringIncomeTransaction.PushBack(RecurringRecord(startDate, endDate, currentDate, amount, sourceName, hasher.Hash(sourceName)));
    return true;
}

bool recurringTransactionManager::addNewExpenseRecurring(const tripleTuple &startDate, const tripleTuple &endDate, const tripleTuple &currentDate, long long amount, const std::string &categoryName) {
    if (amount < 0) {
        return false;
    }
    recurringExpenseTransaction.PushBack(RecurringRecord(startDate, endDate, currentDate, amount, categoryName, hasher.Hash(categoryName)));
    return true;
}

void recurringTransactionManager::deleteRecurringIncome(RecurringDeque::NodePtr node) {
    recurringIncomeTransaction.deleteNode(node);
}

void recurringTransactionManager::deleteRecurringExpense(RecurringDeque::NodePtr node) {
    recurringExpenseTransaction.deleteNode(node);
}

bool recurringTransactionManager::checkRecurringIncome(const std::string &walletName, RecurringDeque::NodePtr node, const tripleTuple &currentDate, const std::string &description) {
    tripleTuple previousTransactionDate = std::get<2>(node->Val);
    tripleTuple startDate = std::get<0>(node->Val);
    tripleTuple endDate = std::get<1>(node->Val);
    long long amount = std::get<3>(node->Val);
    std::string sourceName = std::get<4>(node->Val);

    if (!DATE::longerOneMonth(currentDate, previousTransactionDate)) {
        return false;
    }
    if (DATE::compareDate(currentDate, startDate) == -1) {
        return false;
    }
    while (DATE::longerOneMonth(currentDate, previousTransactionDate)) {
        previousTransactionDate = DATE::NextMonth(previousTransactionDate);

        if (endDate != std::make_tuple(0, 0, 0) && DATE::compareDate(endDate, previousTransactionDate) == -1) {
            deleteRecurringIncome(node);
            return false;
        }

        if (!transactionManager.recordIncome(previousTransactionDate, amount, walletName, sourceName, description)) {
            return false;
        }
        std::get<2>(node->Val) = previousTransactionDate;

        Object obj = Object(previousTransactionDate, sourceName, amount, walletName, description, 3);
        obj.key = hasher.Hash(walletName);
        recurringTransactionTree.ADD(obj);
        recurringHistory.PushBack(obj);

        obj.key = hasher.Hash(sourceName);
        recurringIncomeTree.ADD(obj);
    }
    return true;
}

bool recurringTransactionManager::checkRecurringExpense(const std::string &walletName, RecurringDeque::NodePtr node, const tripleTuple &currentDate, const std::string &description) {
    tripleTuple previousTransactionDate = std::get<2>(node->Val);
    tripleTuple startDate = std::get<0>(node->Val);
    tripleTuple endDate = std::get<1>(node->Val);
    long long amount = std::get<3>(node->Val);
    std::string categoryName = std::get<4>(node->Val);

    if (!DATE::longerOneMonth(currentDate, previousTransactionDate)) {
        return false;
    }
    if (DATE::compareDate(currentDate, startDate) == -1) {
        return false;
    }
    while (DATE::longerOneMonth(currentDate, previousTransactionDate)) {
        previousTransactionDate = DATE::NextMonth(previousTransactionDate);

        if (endDate != std::make_tuple(0, 0, 0) && DATE::compareDate(endDate, previousTransactionDate) == -1) {
            deleteRecurringExpense(node);
            return false;
        }

        if (!transactionManager.recordExpense(previousTransactionDate, amount, walletName, categoryName, description)) {
            return false;
        }
        std::get<2>(node->Val) = previousTransactionDate;

        Object obj = Object(previousTransactionDate, categoryName, -amount, walletName, description, 4);
        obj.key = hasher.Hash(walletName);
        recurringTransactionTree.ADD(obj);
        recurringHistory.PushBack(obj);

        obj.money = amount;
        obj.key = hasher.Hash(categoryName);
        recurringExpenseTree.ADD(obj);
    }
    return true;
}

bool recurringTransactionManager::checkAllIncomeTransaction(const std::string &walletName, const tripleTuple &currentDate, const std::string &description) {
    RecurringDeque::NodePtr currentNode = recurringIncomeTransaction.GetHead();
    while (currentNode) {
        RecurringDeque::NodePtr nextNode = recurringIncomeTransaction.GetNextNode(currentNode);  
        checkRecurringIncome(walletName, currentNode, currentDate, description);
        currentNode = nextNode;
    }
    return true;
}

bool recurringTransactionManager::checkAllExpenseTransaction(const std::string &walletName, const tripleTuple &currentDate, const std::string &description) {
    RecurringDeque::NodePtr currentNode = recurringExpenseTransaction.GetHead();
    while (currentNode) {
        RecurringDeque::NodePtr nextNode = recurringExpenseTransaction.GetNextNode(currentNode);
        checkRecurringExpense(walletName, currentNode, currentDate, description);
        currentNode = nextNode;
    }
    return true;
}

long long recurringTransactionManager::getRecurringIncomeBySource(const std::string &sourceName, const tripleTuple &startDate, const tripleTuple &endDate) {
    return recurringIncomeTree.GetRange(hasher.Hash(sourceName), startDate, endDate);
}

long long recurringTransactionManager::getRecurringExpenseByCategory(const std::string &categoryName, const tripleTuple &startDate, const tripleTuple &endDate) {
    return recurringExpenseTree.GetRange(hasher.Hash(categoryName), startDate, endDate);
}

long long recurringTransactionManager::getTotalRecurringFlow(const tripleTuple &startDate, const tripleTuple &endDate) {
    return recurringTransactionTree.GetRange(startDate, endDate);
}

void recurringTransactionManager::displayHistory() {
    // Added after UI is included
}