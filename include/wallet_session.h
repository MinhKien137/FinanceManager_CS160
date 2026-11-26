#pragma once

#include <string>
#include <tuple>

#include "../include/TransactionManager.h"

struct ACCOUNT {
    std::string name, password;
};

//Extra function
std::tuple<int, int, int> getCurrentDate();
std::string promptOptionalText(const std::string& label);

//Session and transaction console prompts
std::string promptWalletSession(TransactionManager& manager);
void printBalanceInquiry(TransactionManager& manager, const std::string& walletName);
void promptDeposit(TransactionManager& manager, const std::string& walletName);
void promptWithdraw(TransactionManager& manager, const std::string& walletName);