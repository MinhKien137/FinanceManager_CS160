#pragma once

#include <string>

#include "deque.h"

struct ACCOUNT {
    std::string name, password;

    ACCOUNT ();
    ACCOUNT (std::string NAME, std::string PASSWORD);
};

extern DEQUE<ACCOUNT> accountDeque;