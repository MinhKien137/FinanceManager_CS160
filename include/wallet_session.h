#pragma once

#include <string>
#include <tuple>

#include "../include/TransactionManager.h"

struct ACCOUNT {
    std::string name;
    std::string password;
};

std::tuple<int, int, int> promptDate();
std::string promptWalletSession(TransactionManager& manager);
void printBalanceInquiry(TransactionManager& manager, const std::string& walletName);
void promptDeposit(TransactionManager& manager, const std::string& walletName);
void promptWithdraw(TransactionManager& manager, const std::string& walletName);