#pragma once

#include <string>
#include <tuple>
#include <utility>

#include "object.h"
#include "deque.h"
#include "date.h"

using tp = std::tuple <int, int, int>;

// This BST compares dates

class BST_DATE {
private:
    struct node {
        // date: <year, month, day>
        tp date;
        long long TotalInc, TotalExp;
        node *child[2];

        node ();
    };

    node *root;

    long long INC(node *t);
    long long EXP(node *t);

    // just use for a year <= 9999
    int EncodeDate(tp date);

    void Add(int DateCode, long long money);

    // To get sum of money <= date
    // define type = TRUE --> Income, type = FALSE --> Expense
    long long get(const tp target, bool type);

    void DELETEALL(node *cur);

    void Remove(int DateCode, long long money);

    std::pair<long long, long long> getTotal();

    BST_DATE(const BST_DATE&) = delete; //Copy constructor
    BST_DATE& operator=(const BST_DATE&) = delete; //Copy assignment operator

public:
    BST_DATE ();
    ~BST_DATE ();
    void ADD(const Object &obj);

    // To get sum of money int time range
    long long GetRange(const tp date1, const tp date2, const bool type);

    void DeleteAll();

    void REMOVE(const Object &obj);

    std::pair<long long, long long> GETTOTAL();
};

// This BST compare keys
// Merge wallets or sources that have the same name at one node

class BST_KEY {
private:
    struct node {
        // val.date of BST_KEY is the last day user update
        // this wallet or income/outcome source

        Object val;
        tp key;
        long long TotalIncome, TotalExpense;
        node *Left, *Right;
        BST_DATE DateTree;

        node ();
        node (const Object &VAL, const tp &key);
    };

    node *root;

    void Add(node *&cur, node *NEW);

    // To Find the target node
    node *TARGET(const tp target, node *cur);

    void DELETEALL(node *cur);

    void DELNODE(node *cur, node *par);

    void DELETENODE(const tp target, node *cur);

    void CollectAll(node *cur, DEQUE<Object> &List);

public:
    BST_KEY ();
    ~BST_KEY ();
    void ADD(const Object &obj, const tp &key);

    // To get total money and latest update
    // of wallet, income/outcome source
    Object get(const tp target);

    // To get sum of money in time range of a wallet or income/outcome sorce
    // Time & wallet base / Annual Income/Expense Overview
    // define type = TRUE --> Income, type = FALSE --> Expense
    long long GetRange(const tp target, const tp date1, const tp date2, const bool type);

    void DeleteNode(const tp target);

    void DeleteAll();

    void RemoveTransaction(const tp &target, const Object &obj);

    bool UpdateInfo(const tp &target, const std::string &newDescription);

    void GetAll(DEQUE<Object> &List);
};

extern BST_KEY walletsTree, incomeTree, expenseTree;
extern BST_DATE allTransactionTree;