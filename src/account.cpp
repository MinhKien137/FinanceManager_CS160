#include "../include/account.h"

ACCOUNT::ACCOUNT () {
    name = password = "";
}

ACCOUNT::ACCOUNT (std::string NAME, std::string PASSWORD) {
    name = NAME;
    password = PASSWORD;
}

DEQUE<ACCOUNT> accountDeque;