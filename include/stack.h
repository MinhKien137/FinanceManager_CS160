#pragma once

#include <iostream>
#include <algorithm>
#include <string>
#include <tuple>

namespace new_stack {

struct Node {
    std::tuple <int, int, int> key;
    std::string name;
    long long money;
    Node *Next;

    Node ();
    Node (const std::tuple <int, int, int> &KEY, const std::string &NAME, const long long &MONEY);
};

struct Stack{
    Node *Top;
    Stack();
    void Push(Node *NEW);
    void Pop();
    Node* TOP();
    void Traverse();
    bool IsEmpty();
    ~Stack();
};

}