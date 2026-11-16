#pragma once

#include <string>
#include <limits>
#include <tuple>

// Use for Wallets, Income sources, Expense sources

struct Object {
    // date: <year, month, day>

    std::tuple <int, int, int> date, key;
    std::string name;
    long long money;
    std::string id;
    std::string walletId;
    std::string SourceOrCategoryId;
    std::string description;
    int type; // 0: Wallet, 1: Income transaction, 2: Expense transaction

    Object ();
    Object (std::tuple <int, int, int> date, const std::string name, long long money, const std::string id, const std::string walletId, const std::string SourceOrCategoryId, const std::string description, int type);
};

Object Trash();

bool IsIncome(const Object& obj);
bool IsExpense(const Object& obj);
