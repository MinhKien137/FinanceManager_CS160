#pragma once

#include <iostream>
#include <algorithm>
#include <string>
#include <tuple>

#include "object.h"
#include "date.h"
#include "use_tuple.h"
#include "hash.h"
#include "bst.h"
class STACK {
private:
    struct Node{
        Object Val;
        Node *next;

        Node();
        Node(const Object &VAL);
        Node(const Node&) = delete;  //Copy constructor 
        Node& operator=(const Node&) = delete; //Copy assignment operator
    };

    Node* head;
    int count;  //All important data members are private to prevent direct access from outside the class. 


    STACK(const STACK&) = delete;  //Copy constructor
    STACK& operator=(const STACK&) = delete; //Copy assignment operator

public:
     STACK();
    ~STACK();
    Object TOP() const;
    int Size() const;
    bool IsEmpty() const;   //These functions are public to allow users to interact with the stack without exposing its internal structure.
    void Push(const Object &Val);
    void Pop();
};
