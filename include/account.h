#pragma once

#include <string>
#include <tuple>

#include "deque.h"

struct ACCOUNT {
    std::string name;
    std::tuple <int, int, int> password;

    ACCOUNT ();
    ACCOUNT (std::string NAME, std::string PASSWORD);
};

ACCOUNT* findAccountInDeque(const std::string& name);

extern DEQUE<ACCOUNT> accountDeque;