#pragma once

#include <string>
#include <tuple>

#include "../include/TransactionManager.h"
#include "../include/recurringTransactionManager.h"

struct ACCOUNT {
    std::string name, password;
};

//Extra function
std::string promptOptionalText(const std::string& label);

//Session and transaction console prompts
std::string promptWalletSession();
void ensureDataDirectoryExists();
bool appendTransactionToFile(const Object& txObj);
bool promptWalletMenu(recurringTransactionManager& recurring, const std::string& walletName);
void printBalanceInquiry(const std::string& walletName);
void promptDeposit(const std::string& walletName);
void promptWithdraw(const std::string& walletName);
void promptHistoryView(const std::string& walletName);
void promptRangeStats(const std::string& walletName);
void promptRecurringTransactions(recurringTransactionManager& recurring, const std::string& walletName);
void promptSourceCategoryManagement(const std::string& walletName);