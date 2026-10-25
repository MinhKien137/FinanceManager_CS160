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
    int count;
    Stack();
    ~Stack();

    Stack(const Stack&) = delete; // double free error prevention
    Stack& operator=(const Stack&) = delete;

    void Push(const std::tuple <int, int, int> &KEY, const std::string &NAME,const long long &MONEY);
    void Push(Node *NEW);
    void Pop();
    Node* TOP() const;
    void Traverse() const;
    bool IsEmpty() const;
    int Size() const;
};

}
