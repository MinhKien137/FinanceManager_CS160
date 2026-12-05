#pragma once

#include <string>
#include <tuple>
#include <ctime>

namespace DATE {
    const int days[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    int NumDay(int month, int year);

    std::tuple<int, int, int> getCurrentDate();

    std::tuple <int, int, int> LastDay(const std::tuple <int, int, int> &date);

    std::tuple <int, int, int> NextDay(const std::tuple <int, int, int> &date);

    bool longerOneMonth(const std::tuple <int, int, int> &date1,const std::tuple <int, int, int> &date2);

    std::tuple <int, int, int> NextMonth(const std::tuple <int, int, int> &date);

    // This avoids day-drift when originDay > days in the target month.
    std::tuple <int, int, int> AddMonths(const std::tuple <int, int, int> &base, int k, int originDay);

    int compareDate(const std::tuple <int, int, int> &date1,const std::tuple <int, int, int> &date2);

    std::string dateStr(const std::tuple<int, int, int>& d);
}