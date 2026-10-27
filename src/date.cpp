#include "../include/date.h"

int DATE::NumDay(int month, int year) {
    if (month == 2) {
        if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0)) return 29;
        else return 28;
    }
    return days[month];
}

std::tuple <int, int, int> DATE::LastDay(const std::tuple <int, int, int> &date) {
    int day = std::get<2>(date), month = std::get<1>(date), year = std::get<0>(date);

    if (day == 1) {
        if (month == 1) {
            return std::make_tuple(year - 1, 12, 31);
        } else {
            return std::make_tuple(year, month - 1, NumDay(month - 1, year));
        }
    }

    return std::make_tuple(year, month, day - 1);
}

std::tuple <int, int, int> DATE::NextDay(const std::tuple <int, int, int> &date) {
    int day = std::get<2>(date), month = std::get<1>(date), year = std::get<0>(date);

    if (day == NumDay(month, year)) {
        if (month == 12) {
            return std::make_tuple(year + 1, 1, 1);
        } else {
            return std::make_tuple(year, month + 1, 1);
        }
    }

    return std::make_tuple(year, month, day + 1);
}