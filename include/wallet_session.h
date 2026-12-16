#pragma once

#include <sstream>
#include <string>
#include <tuple>
#include <cctype>

#include "recurringTransactionManager.h"
#include "TransactionManager.h"
#include "account.h"

void ClearScreen();

void PauseScreen();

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

bool promptTransactionDate(std::tuple<int, int, int>& outDate);

void promptHistoryView(const std::string& walletName);

void promptDateRange(std::tuple <int, int, int> &startDate, std::tuple <int, int, int> &endDate);

void promptRangeStats(const std::string& walletName);

void promptRecurringTransactions(recurringTransactionManager& recurring, const std::string& walletName);

bool rewriteTransactionsNameinFile(const char* path, int type, const std::string &oldName, const std::string &newName);

void promptSourceCategoryManagement(recurringTransactionManager& recurring, const std::string& walletName);

int promptWalletSettings(recurringTransactionManager& recurring, const std::string& walletName);

std::string moneyStr(long long v);

std::string fitText(const std::string& s, size_t width);

void printCentered(const std::string& text);

void printRow(const std::string& label, const std::string& value);

void printWelcomeBanner();

void printDashboard();

void promptAllWalletsStats();

bool rewriteWalletRecords(const char* path, const std::string& oldName, const std::string& newName, const std::string* newDescription, bool isWalletFile);

bool saveAllAccounts();

bool removeAccountByName(const std::string& name);

bool promptYears(ARRAY<int>& years);

void promptOverallStatistics();

std::string readPasswordMarked(const std::string &prompt, bool* outEof = nullptr, bool* outInvalid = nullptr);