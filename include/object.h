#pragma once

#include <string>
#include <limits>
#include <tuple>
#include "hash.h"
// Use for Wallets, Income sources, Expense sources

struct Object {
    // date: <year, month, day>

    std::tuple <int, int, int> date, WalletKey, SourceKey;
    std::string name;
    long long money;
    std::string walletId;
    std::string description;
    int type; // 0: Wallet, 1: Income transaction, 2: Expense transaction

    Object ();
    Object (std::tuple <int, int, int> date, const std::string name, long long money, const std::string walletId, const std::string description, int type);
};

Object Trash();

bool IsIncome(const Object& obj);
bool IsExpense(const Object& obj);
