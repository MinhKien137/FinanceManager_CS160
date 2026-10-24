#include "../include/stack.h"

namespace new_stack {

Node::Node(){
    key = std::make_tuple(0, 0, 0);
    name = "";
    money = 0ll;
    Next = nullptr;
}

Node::Node(const std::tuple <int, int, int> &KEY, const std::string &NAME, const long long &MONEY){
    key = KEY;
    name = NAME;
    money = MONEY;
    Next = nullptr;
}

Stack::Stack(){
    Top = nullptr;
}

bool Stack::IsEmpty(){
    return Top == nullptr;
}

void Stack::Push(Node *NEW){
    if(NEW==nullptr) return;
    NEW->Next = Top;
    Top = NEW;
}

void Stack::Pop(){
    if(Top==nullptr) return;
    Node *tmp = Top;
    Top = Top->Next;
    delete tmp;
}

void Stack::TOP(){
    if(Top==nullptr) return;
    std::cout << std::get<0>(Top->key) << " " << std::get<1>(Top->key) << " " << std::get<2>(Top->key) << " " << Top->name << " " << Top->money << std::endl;
}

void Stack::Traverse(){
    if(IsEmpty()) return;
    Node *cur = Top;
    while(cur!=nullptr){
        std::cout << std::get<0>(cur->key) << " " << std::get<1>(cur->key) << " " << std::get<2>(cur->key) << " " << cur->name << " " << cur->money << std::endl;
        cur = cur->Next;
    }
}

Stack::~Stack(){
    while(!IsEmpty()){
        Pop();
    }
}

}