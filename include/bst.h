#pragma once

#include <string>
#include <tuple>

#include "use_tuple.h"
#include "Random.h"
#include "object.h"
#include "deque.h"
#include "date.h"

// This BST compares dates

class BST_DATE {
private:
    struct node {
        // date: <year, month, day>
        std::tuple <int, int, int> date;
        long long money, sum;

        node *Left, *Right;

        node ();
        node (const Object &VAL);
    };

    node *root;
    int num;

    void Add(node *cur, node *NEW);

    // To get sum of money <= date
    long long get(const std::tuple <int, int, int> target, node *cur);

    // reconstruct BST_DATE to guarantee time complexity
    // because they usually be added in ascending order
    void BrowseAll(DEQUE < std::pair < std::tuple <int, int, int>, long long> > &q, node *cur);

    void rebuild();

public:
    BST_DATE ();

    void ADD(const Object &obj);

    // To get sum of money int time range
    long long GetRange(const std::tuple <int, int, int> date1, const std::tuple <int, int, int> date2);
};

// This BST compare keys
// Merge wallets or sources that have the same name at one node

class BST_KEY {
private:
    struct node {
        // val.date of BST_KEY is the last day user update
        // this wallet or income/outcome source

        Object val;
        node *Left, *Right;
        BST_DATE DateTree;

        node ();
        node (const Object &VAL);

        std::tuple <int, int, int> KEY();
    };

    node *root;

    void Add(node *cur, node *NEW);

    // To Find the target node
    node *TARGET(const std::tuple <int, int, int> target, node *cur);

public:
    BST_KEY ();

    void ADD(const Object &obj);

    // To get total money and latest update
    // of wallet, income/outcome source
    Object get(const std::tuple <int, int, int> target);

    // To get sum of money in time range of a wallet or income/outcome sorce
    // Time & wallet base / Annual Income/Expense Overview
    long long GetRange(const std::tuple <int, int, int> target, const std::tuple <int, int, int> date1, const std::tuple <int, int, int> date2);
};

extern BST_DATE walletsTree;