#pragma once

#include <iostream>
#include <string>
#include <tuple>

struct Node {
    std::tuple <int, int, int> key;
    std::string name;
    long long money;
    Node *Left, *Right;

    Node ();
    Node (const std::tuple <int, int, int> &KEY, const std::string &NAME, const long long &MONEY);
    bool operator < (const Node &o) const;
};

struct BST {
    Node *root;

    BST ();

    void AddNode(Node *NEW);
    void Add(Node *NEW, Node *cur);
};