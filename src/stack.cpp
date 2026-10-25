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
    count = 0;
}

bool Stack::IsEmpty() const{
    return Top == nullptr;
}

void Stack::Push(Node *NEW){
    if(NEW==nullptr) return;
    NEW->Next = Top;
    Top = NEW;
    count++;
}

void Stack::Push(const std::tuple <int, int, int> &KEY, const std::string &NAME,const long long &MONEY){
    Node *NEW = new Node(KEY, NAME, MONEY);
    NEW->Next = Top;
    Top = NEW;
    count++;
}

void Stack::Pop(){
    if(Top==nullptr) return;
    Node *tmp = Top;
    Top = Top->Next;
    delete tmp;
    count--;
}

Node* Stack::TOP() const{
    if(Top==nullptr) return nullptr;
    return Top;
}

void Stack::Traverse() const{
    if(IsEmpty()) return;
    Node *cur = Top;
    while(cur!=nullptr){
        std::cout << std::get<0>(cur->key) << " " << std::get<1>(cur->key) << " " << std::get<2>(cur->key) << " " << cur->name << " " << cur->money << std::endl;
        cur = cur->Next;
    }
}

int Stack::Size() const{
    return count;
}

Stack::~Stack(){
    while(!IsEmpty()){
        Pop();
    }
}

}
