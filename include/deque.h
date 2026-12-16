#pragma once

#include "object.h"

template <typename T> class DEQUE{
private:
    struct Node{
        T Val;
        Node *next;
        Node *prev;
        Node();
        Node(const T &VAL);
        Node(const Node&) = delete;  //Copy constructor
        Node& operator=(const Node&) = delete; //Copy assignment operator
    };
    Node *head, *tail;
    int size;

    DEQUE(const DEQUE&) = delete; //Copy constructor
    DEQUE& operator=(const DEQUE&) = delete; //Copy assignment operator


public:
    using NodePtr = Node*; 

    DEQUE();
    ~DEQUE();
    void PushFront(const T &Val);
    void PushBack(const T &Val);
    void PopBack();
    void PopFront();
    void deleteNode(NodePtr p);
    NodePtr GetHead();
    NodePtr GetTail();
    NodePtr GetNextNode(NodePtr node);
    NodePtr GetPrevNode(NodePtr node);

    T Front() const;
    T Back() const;
    int Size() const;
    bool IsEmpty() const;
};

#include "../src/deque.tpp"