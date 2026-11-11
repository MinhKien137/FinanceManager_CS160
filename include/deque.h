#pragma once

#include "object.h"


class DEQUE{
private:
    struct Node{
        Object Val;
        Node *next;
        Node *prev;
        Node();
        Node(const Object &VAL);
        Node(const Node&) = delete;  //Copy constructor
        Node& operator=(const Node&) = delete; //Copy assignment operator
    };
    Node *head, *tail;
    int size;

    DEQUE(const DEQUE&) = delete; //Copy constructor
    DEQUE& operator=(const DEQUE&) = delete; //Copy assignment operator


public:
    DEQUE();
    ~DEQUE();
    void PushFront(const Object &Val);
    void PushBack(const Object &Val);
    void PopBack();
    void PopFront();

    Object Front() const;
    Object Back() const;
    int Size() const;
    bool IsEmpty() const;
};
