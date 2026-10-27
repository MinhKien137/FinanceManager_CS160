#pragma once

#include <tuple>

namespace DATE {
    const int days[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    int NumDay(int month, int year);

    std::tuple <int, int, int> LastDay(const std::tuple <int, int, int> &date);

    std::tuple <int, int, int> NextDay(const std::tuple <int, int, int> &date);
};