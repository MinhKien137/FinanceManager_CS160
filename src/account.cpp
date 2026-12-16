#include "../include/account.h"

ACCOUNT::ACCOUNT () {
    name = "";
    password = std::make_tuple(0, 0, 0);
}

ACCOUNT::ACCOUNT (std::string NAME, std::string PASSWORD) {
    name = NAME;
    password = hasher.Hash(PASSWORD);
}

ACCOUNT* findAccountInDeque(const std::string& name){
    DEQUE<ACCOUNT>::NodePtr cur = accountDeque.GetHead();
    while (cur != nullptr){
        if (cur -> Val.name == name){
            return &(cur -> Val);
        }
        cur = accountDeque.GetNextNode(cur);
    }
    return nullptr;
}

DEQUE<ACCOUNT> accountDeque;