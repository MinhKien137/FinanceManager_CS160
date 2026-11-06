#include "../include/stack.h"

// AI02, AI04

STACK::Node::Node(){
    Val.date = Val.key = std::make_tuple(0,0,0);
    Val.name = "";
    Val.money = 0ll;
    next = nullptr;
}

STACK::Node::Node(const Object &VAL){
    Val = VAL;
    next = nullptr;
}

STACK::STACK(){
    STACK::head = nullptr;
    STACK::count = 0;
}

bool STACK::IsEmpty() const{
    return head==nullptr;
}

Object STACK::TOP() const{
    if(head==nullptr) return Trash();
    return head->Val;
}


int STACK::Size() const{
    return count;
}

void STACK::Pop(){
    if(head==nullptr) return;
    Node *tmp=head;
    head=head->next;
    delete tmp;
    --count;
}

void STACK::Push(const Object &Val){
    Node* New = new Node(Val);
    New->next=head;
    head=New;
    count++;
}

STACK::~STACK(){
    while(!IsEmpty()){
        Pop();
    }
}
