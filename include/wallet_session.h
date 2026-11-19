#pragma once

#include <string>
#include <tuple>
#include "../include/TransactionManager.h"

std::tuple<int, int, int> promptDate();
std::string promptWalletSession(TransactionManager& manager);
