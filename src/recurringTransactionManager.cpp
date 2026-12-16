#include "../include/recurringTransactionManager.h"
#include "../include/wallet_session.h"
#include "../include/data.h"
#include <fstream>

static const char* RECURRING_DATA_PATH = "data/recurring.bin";
static const char* RECURRING_HISTORY_PATH = "data/recurring_history.bin";

//AI08, AI13
recurringTransactionManager::recurringTransactionManager(TransactionManager &transactionManager)
    : transactionManager(transactionManager) {
}

bool recurringTransactionManager::addNewIncomeRecurring(const tp &startDate, const tp &endDate, long long amount, const std::string &sourceName, const std::string &walletName, const std::string &description) {
    if (walletName == "ALL" || walletName == "NOVALUE" || sourceName == "ALL" || sourceName == "NOVALUE") {
        return false;
    }
    if (amount <= 0 || sourceName.empty() || walletName.empty()) {
        return false;
    }
    if (walletsTree.get(hasher.Hash(walletName)).type == -1) {
        return false;
    }
    if (endDate != std::make_tuple(0, 0, 0) && DATE::compareDate(startDate, endDate) > 0) {
        return false;
    }
    recurringIncomeTransaction.PushBack(RecurringRecord(startDate, endDate, amount, sourceName, hasher.Hash(sourceName), walletName, description));
    checkRecurringIncome(recurringIncomeTransaction.GetTail(), DATE::getCurrentDate());
    saveRecurringRules();
    return true;
}

bool recurringTransactionManager::addNewExpenseRecurring(const tp &startDate, const tp &endDate, long long amount, const std::string &categoryName, const std::string &walletName, const std::string &description) {
    if (walletName == "ALL" || walletName == "NOVALUE" || categoryName == "ALL" || categoryName == "NOVALUE") {
        return false;
    }
    if (amount <= 0 || categoryName.empty() || walletName.empty()) {
        return false;
    }
    if (walletsTree.get(hasher.Hash(walletName)).type == -1) {
        return false;
    }
    if (endDate != std::make_tuple(0, 0, 0) && DATE::compareDate(startDate, endDate) > 0) {
        return false;
    }
    recurringExpenseTransaction.PushBack(RecurringRecord(startDate, endDate, amount, categoryName, hasher.Hash(categoryName), walletName, description));
    checkRecurringExpense(recurringExpenseTransaction.GetTail(), DATE::getCurrentDate());
    saveRecurringRules();
    return true;
}

void recurringTransactionManager::deleteRecurringIncome(RecurringDeque::NodePtr node) {
    recurringIncomeTransaction.deleteNode(node);
}

void recurringTransactionManager::deleteRecurringExpense(RecurringDeque::NodePtr node) {
    recurringExpenseTransaction.deleteNode(node);
}

bool recurringTransactionManager::deleteRecurringIncomeByUser(const std::string &walletName, const std::string &sourceName) {
    bool deleted = false;
    RecurringDeque::NodePtr currentNode = recurringIncomeTransaction.GetHead();
    while (currentNode) {
        RecurringDeque::NodePtr nextNode = recurringIncomeTransaction.GetNextNode(currentNode);
        if (currentNode->Val.key == hasher.Hash(sourceName) && currentNode->Val.walletName == walletName) {
            recurringIncomeTransaction.deleteNode(currentNode);
            deleted = true;
        }
        currentNode = nextNode;
    }
    if (deleted) saveRecurringRules();
    return deleted;
}

bool recurringTransactionManager::deleteRecurringExpenseByUser(const std::string &walletName, const std::string &categoryName) {
    bool deleted = false;
    RecurringDeque::NodePtr currentNode = recurringExpenseTransaction.GetHead();
    while (currentNode) {
        RecurringDeque::NodePtr nextNode = recurringExpenseTransaction.GetNextNode(currentNode);
        if (currentNode->Val.key == hasher.Hash(categoryName) && currentNode->Val.walletName == walletName) {
            recurringExpenseTransaction.deleteNode(currentNode);
            deleted = true;
        }
        currentNode = nextNode;
    }
    if (deleted) saveRecurringRules();
    return deleted;
}

bool recurringTransactionManager::checkRecurringIncome(RecurringDeque::NodePtr node, const tp &currentDate) {
    if (node == nullptr) {
        return true;
    }
    tp startDate        = node->Val.StartDate;
    tp endDate          = node->Val.EndDate;
    long long amount    = node->Val.amount;
    std::string sourceName  = node->Val.name;
    std::string walletName  = node->Val.walletName;
    std::string description = node->Val.description;
    int originDay       = node->Val.originDay;

    if (walletsTree.get(hasher.Hash(walletName)).type == -1) {
        deleteRecurringIncome(node);
        return true;
    }

    // Guard: rule hasn't started yet.
    if (DATE::compareDate(currentDate, startDate) == -1) {
        return true;
    }

    int k = node->Val.doneMonths;   // 0 on first call → generates startDate+0 = startDate ✓

    while (true) {
        tp txDate = DATE::AddMonths(startDate, k, originDay);

        if (DATE::compareDate(txDate, currentDate) > 0) break;

        if (endDate != std::make_tuple(0, 0, 0) && DATE::compareDate(txDate, endDate) > 0) {
            deleteRecurringIncome(node);
            return true;
        }

        if (!transactionManager.recordIncome(txDate, amount, walletName, sourceName, description)) {
            return false;
        }
        appendTransactionToFile(Object(txDate, sourceName, amount, walletName, description, 1));

        // Persist progress BEFORE the next iteration so a crash / repeated call
        // cannot double-book this month.
        node->Val.doneMonths = ++k;
        node->Val.LastDate   = txDate;   // kept for display only

        Object obj = Object(txDate, sourceName, amount, walletName, description, 1);
        recurringTransactionTree.ADD(obj);
        recurringHistory.PushBack(obj);
        appendRecurringHistory(obj);

        recurringIncomeTree.ADD(obj, obj.SourceKey);
    }
    return true;
}

bool recurringTransactionManager::checkRecurringExpense(RecurringDeque::NodePtr node, const tp &currentDate) {
    if (node == nullptr) {
        return true;
    }
    tp startDate          = node->Val.StartDate;
    tp endDate            = node->Val.EndDate;
    long long amount      = node->Val.amount;
    std::string categoryName = node->Val.name;
    std::string walletName   = node->Val.walletName;
    std::string description  = node->Val.description;
    int originDay            = node->Val.originDay;

    if (walletsTree.get(hasher.Hash(walletName)).type == -1) {
        deleteRecurringExpense(node);
        return true;
    }

    if (DATE::compareDate(currentDate, startDate) == -1) {
        return true;
    }

    int k = node->Val.doneMonths;

    while (true) {
        tp txDate = DATE::AddMonths(startDate, k, originDay);

        if (DATE::compareDate(txDate, currentDate) > 0) break;

        if (endDate != std::make_tuple(0, 0, 0) && DATE::compareDate(txDate, endDate) > 0) {
            deleteRecurringExpense(node);
            return true;
        }

        if (!transactionManager.recordExpense(txDate, amount, walletName, categoryName, description)) {
            return false;
        }
        appendTransactionToFile(Object(txDate, categoryName, -amount, walletName, description, 2));

        node->Val.doneMonths = ++k;
        node->Val.LastDate   = txDate;   // kept for display only

        Object obj = Object(txDate, categoryName, -amount, walletName, description, 2);
        recurringTransactionTree.ADD(obj);
        recurringHistory.PushBack(obj);
        appendRecurringHistory(obj);

        recurringExpenseTree.ADD(obj, obj.SourceKey);
    }
    return true;
}

bool recurringTransactionManager::checkAllIncomeTransaction(const tp &currentDate, const std::string &walletName) {
    bool ok = true;
    RecurringDeque::NodePtr currentNode = recurringIncomeTransaction.GetHead();
    while (currentNode) {
        RecurringDeque::NodePtr nextNode = recurringIncomeTransaction.GetNextNode(currentNode);
        if (walletName.empty() || currentNode->Val.walletName == walletName) {
            if (!checkRecurringIncome(currentNode, currentDate)) ok = false;
        }
        currentNode = nextNode;
    }
    saveRecurringRules();
    return ok;
}

bool recurringTransactionManager::checkAllExpenseTransaction(const tp &currentDate, const std::string &walletName) {
    bool ok = true;
    RecurringDeque::NodePtr currentNode = recurringExpenseTransaction.GetHead();
    while (currentNode) {
        RecurringDeque::NodePtr nextNode = recurringExpenseTransaction.GetNextNode(currentNode);
        if (walletName.empty() || currentNode->Val.walletName == walletName) {
            if (!checkRecurringExpense(currentNode, currentDate)) ok = false;
        }
        currentNode = nextNode;
    }
    saveRecurringRules();
    return ok;
}

long long recurringTransactionManager::getRecurringIncomeBySource(const std::string &sourceName, const tp &startDate, const tp &endDate) {
    if (DATE::compareDate(startDate, endDate) > 0) {
        return 0ll;
    }
    return recurringIncomeTree.GetRange(hasher.Hash(sourceName), startDate, endDate, true);
}

long long recurringTransactionManager::getRecurringExpenseByCategory(const std::string &categoryName, const tp &startDate, const tp &endDate) {
    if (DATE::compareDate(startDate, endDate) > 0) {
        return 0ll;
    }
    return recurringExpenseTree.GetRange(hasher.Hash(categoryName), startDate, endDate, false);
}

void recurringTransactionManager::saveRecurringRules() {
    ensureDataDirectoryExists();
    std::ofstream outFile(RECURRING_DATA_PATH, std::ios::binary | std::ios::trunc);
    if (!outFile.is_open()) return;

    int ruleType = 1;
    RecurringDeque::NodePtr currentNode = recurringIncomeTransaction.GetHead();
    while (currentNode) {
        outFile.write(reinterpret_cast<const char*>(&ruleType), sizeof(ruleType));
        WRITE::WriteReccuring(currentNode->Val, outFile);
        currentNode = recurringIncomeTransaction.GetNextNode(currentNode);
    }

    ruleType = 2;
    currentNode = recurringExpenseTransaction.GetHead();
    while (currentNode) {
        outFile.write(reinterpret_cast<const char*>(&ruleType), sizeof(ruleType));
        WRITE::WriteReccuring(currentNode->Val, outFile);
        currentNode = recurringExpenseTransaction.GetNextNode(currentNode);
    }
}

void recurringTransactionManager::loadRecurringRules() {
    std::ifstream inFile(RECURRING_DATA_PATH, std::ios::binary);
    if (!inFile.is_open()) return;
    while (inFile.peek() != std::ifstream::traits_type::eof()) {
        int ruleType = 0;
        inFile.read(reinterpret_cast<char*>(&ruleType), sizeof(ruleType));
        if (!inFile) break;
        RecurringRecord record;
        READ::ReadReccuring(record, inFile);
        if (!inFile) break;
        if (ruleType == 1) recurringIncomeTransaction.PushBack(record);
        else if (ruleType == 2) recurringExpenseTransaction.PushBack(record);
    }
}

void recurringTransactionManager::renameWalletInRules(const std::string &oldWalletName, const std::string &newWalletName) {
    RecurringDeque::NodePtr node = recurringIncomeTransaction.GetHead();
    while (node) {
        if (node->Val.walletName == oldWalletName) node->Val.walletName = newWalletName;
        node = recurringIncomeTransaction.GetNextNode(node);
    }
    node = recurringExpenseTransaction.GetHead();
    while (node) {
        if (node->Val.walletName == oldWalletName) node->Val.walletName = newWalletName;
        node = recurringExpenseTransaction.GetNextNode(node);
    }
    saveRecurringRules();
    bool historyChanged = false;
    DEQUE<Object>::NodePtr h = recurringHistory.GetHead();
    while (h) {
        if (h->Val.walletId == oldWalletName) {
            h->Val.walletId = newWalletName;
            h->Val.WalletKey = hasher.Hash(newWalletName);
            historyChanged = true;
        }
        h = recurringHistory.GetNextNode(h);
    }
    if (historyChanged) saveRecurringHistory();
}

void recurringTransactionManager::removeWalletRules(const std::string &walletName) {
    RecurringDeque::NodePtr node = recurringIncomeTransaction.GetHead();
    while (node) {
        RecurringDeque::NodePtr next = recurringIncomeTransaction.GetNextNode(node);
        if (node->Val.walletName == walletName) recurringIncomeTransaction.deleteNode(node);
        node = next;
    }
    node = recurringExpenseTransaction.GetHead();
    while (node) {
        RecurringDeque::NodePtr next = recurringExpenseTransaction.GetNextNode(node);
        if (node->Val.walletName == walletName) recurringExpenseTransaction.deleteNode(node);
        node = next;
    }
    saveRecurringRules();
    purgeHistory(0, "", walletName);
}

int recurringTransactionManager::removeRulesBySource(const std::string &sourceName) {
    int removed = 0;
    const tp key = hasher.Hash(sourceName);
    RecurringDeque::NodePtr node = recurringIncomeTransaction.GetHead();
    while (node) {
        RecurringDeque::NodePtr next = recurringIncomeTransaction.GetNextNode(node);
        if (node->Val.key == key) {
            recurringIncomeTransaction.deleteNode(node);
            ++removed;
        }
        node = next;
    }
    if (removed > 0) saveRecurringRules();
    purgeHistory(1, sourceName, "");
    return removed;
}

int recurringTransactionManager::removeRulesByCategory(const std::string &categoryName) {
    int removed = 0;
    const tp key = hasher.Hash(categoryName);
    RecurringDeque::NodePtr node = recurringExpenseTransaction.GetHead();
    while (node) {
        RecurringDeque::NodePtr next = recurringExpenseTransaction.GetNextNode(node);
        if (node->Val.key == key) {
            recurringExpenseTransaction.deleteNode(node);
            ++removed;
        }
        node = next;
    }
    if (removed > 0) saveRecurringRules();
    purgeHistory(2, categoryName, "");
    return removed;
}

int recurringTransactionManager::renameSourceInRules(const std::string &oldName, const std::string &newName) {
    int changed = 0;
    const tp oldKey = hasher.Hash(oldName);
    const tp newKey = hasher.Hash(newName);
    RecurringDeque::NodePtr node = recurringIncomeTransaction.GetHead();
    while (node) {
        if (node->Val.key == oldKey) {
            node->Val.name = newName;
            node->Val.key = newKey;
            ++changed;
        }
        node = recurringIncomeTransaction.GetNextNode(node);
    }
    if (changed > 0) saveRecurringRules();
    renameHistory(1, oldName, newName);
    return changed;
}

int recurringTransactionManager::renameCategoryInRules(const std::string &oldName, const std::string &newName) {
    int changed = 0;
    const tp oldKey = hasher.Hash(oldName);
    const tp newKey = hasher.Hash(newName);
    RecurringDeque::NodePtr node = recurringExpenseTransaction.GetHead();
    while (node) {
        if (node->Val.key == oldKey) {
            node->Val.name = newName;
            node->Val.key = newKey;
            ++changed;
        }
        node = recurringExpenseTransaction.GetNextNode(node);
    }
    if (changed > 0) saveRecurringRules();
    renameHistory(2, oldName, newName);
    return changed;
}

void recurringTransactionManager::appendRecurringHistory(const Object &obj) {
    ensureDataDirectoryExists();
    std::ofstream outFile(RECURRING_HISTORY_PATH, std::ios::binary | std::ios::app);
    if (!outFile.is_open()) return;
    WRITE::WriteObject(obj, outFile);
}

void recurringTransactionManager::saveRecurringHistory() {
    ensureDataDirectoryExists();
    std::ofstream outFile(RECURRING_HISTORY_PATH, std::ios::binary | std::ios::trunc);
    if (!outFile.is_open()) return;
    DEQUE<Object>::NodePtr node = recurringHistory.GetHead();
    while (node) {
        WRITE::WriteObject(node->Val, outFile);
        node = recurringHistory.GetNextNode(node);
    }
}

void recurringTransactionManager::rebuildHistoryTrees() {
    recurringIncomeTree.DeleteAll();
    recurringExpenseTree.DeleteAll();
    recurringTransactionTree.DeleteAll();
    DEQUE<Object>::NodePtr node = recurringHistory.GetHead();
    while (node) {
        recurringTransactionTree.ADD(node->Val);
        if (node->Val.type == 1) recurringIncomeTree.ADD(node->Val, node->Val.SourceKey);
        else if (node->Val.type == 2) recurringExpenseTree.ADD(node->Val, node->Val.SourceKey);
        node = recurringHistory.GetNextNode(node);
    }
}

void recurringTransactionManager::loadRecurringHistory() {
    std::ifstream inFile(RECURRING_HISTORY_PATH, std::ios::binary);
    if (!inFile.is_open()) return;
    while (inFile.peek() != std::ifstream::traits_type::eof()) {
        Object obj;
        READ::ReadObject(obj, inFile);
        if (!inFile) break;
        recurringHistory.PushBack(obj);
    }
    rebuildHistoryTrees();
}

int recurringTransactionManager::purgeHistory(int type, const std::string &name, const std::string &walletName) {
    int purged = 0;
    DEQUE<Object>::NodePtr node = recurringHistory.GetHead();
    while (node) {
        DEQUE<Object>::NodePtr next = recurringHistory.GetNextNode(node);
        bool match = (type == 0) ? (node->Val.walletId == walletName)
                                 : (node->Val.type == type && node->Val.name == name);
        if (match) {
            recurringHistory.deleteNode(node);
            ++purged;
        }
        node = next;
    }
    if (purged > 0) {
        saveRecurringHistory();
        rebuildHistoryTrees();
    }
    return purged;
}

int recurringTransactionManager::renameHistory(int type, const std::string &oldName, const std::string &newName) {
    int changed = 0;
    const tp newKey = hasher.Hash(newName);
    DEQUE<Object>::NodePtr node = recurringHistory.GetHead();
    while (node) {
        if (node->Val.type == type && node->Val.name == oldName) {
            node->Val.name = newName;
            node->Val.SourceKey = newKey;
            ++changed;
        }
        node = recurringHistory.GetNextNode(node);
    }
    if (changed > 0) {
        saveRecurringHistory();
        rebuildHistoryTrees();
    }
    return changed;
}