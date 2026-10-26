#pragma once

#include <iostream>
#include <string>
#include <limits>
#include <tuple>

// Use for Wallets, Income sources, Expense sources

struct Object {
    // date: <year, month, day>

    std::tuple <int, int, int> date, key;
    std::string name;
    long long money;

    Object ();
};

Object Trash();