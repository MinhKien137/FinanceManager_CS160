#include "../include/deque.h"

DEQUE::Node::Node() : Val(), next(nullptr), prev(nullptr) {}

DEQUE::Node::Node(const Object &VAL) : Val(VAL), next(nullptr), prev(nullptr) {}

DEQUE::DEQUE() : head(nullptr), tail(nullptr), size(0) {}

bool DEQUE::IsEmpty() const{
    return head == nullptr;
}

int DEQUE::Size() const{
    return size;
}

void DEQUE::PushBack(const Object &Val){
    Node* New = new Node(Val);
    if(head == nullptr && tail == nullptr){
        head = tail = New;
        size++;
        return;
    }
    tail->next=New;
    New->prev=tail;
    tail=New;
    size++;
}

void DEQUE::PushFront(const Object &Val){
    Node* New = new Node(Val);
    if(head == nullptr && tail == nullptr){
        head = tail = New;
        size++;
        return;
    }
    New->next=head;
    head->prev=New;
    head=New;
    size++;
}

Object DEQUE::Front() const{
    if(IsEmpty()) return Trash();
    return head->Val;
}

Object DEQUE::Back() const{
    if(IsEmpty()) return Trash();
    return tail->Val;
}

void DEQUE::PopBack(){
    if(IsEmpty()) return;
    Node* tmp = tail;
    tail=tail->prev;
    if(tail!=nullptr){
        tail->next=nullptr;
    }
    else head=nullptr;
    delete tmp;
    size--;
}

void DEQUE::PopFront(){
    if(IsEmpty()) return;
    Node* tmp = head;
    head=head->next;
    if(head!=nullptr){
        head->prev=nullptr;
    }
    else tail=nullptr;
    delete tmp;
    size--;
}

DEQUE::~DEQUE(){
    while(!IsEmpty()){
        PopBack();
    }
}
