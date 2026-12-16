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

//Automatically update year, month, day
std::tuple<int, int, int> DATE::getCurrentDate(){
    std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);
    int year = local -> tm_year + 1900;
    int month = local -> tm_mon + 1;
    int day = local -> tm_mday;
    return std::make_tuple(year, month, day);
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

bool DATE::longerOneMonth(const std::tuple<int,int,int> &date1, const std::tuple<int,int,int> &date2){
    return DATE::compareDate(date1, DATE::NextMonth(date2)) >= 0;
}

std::tuple <int, int, int> DATE::NextMonth(const std::tuple <int, int, int> &date) {
    int day = std::get<2>(date), month = std::get<1>(date), year = std::get<0>(date);

    month++;
    if(month>12){
        month =1;
        year++;
    }
    if(day>DATE::NumDay(month,year)){
        day = DATE::NumDay(month,year);
    }

    return std::make_tuple(year, month, day);
}
std::tuple<int,int,int> DATE::AddMonths(const std::tuple<int,int,int> &base, int k, int originDay) {
    int year  = std::get<0>(base);
    int month = std::get<1>(base);

    month += k;
    year  += (month - 1) / 12;
    month  = (month - 1) % 12 + 1;

    int day = originDay;
    int maxDay = DATE::NumDay(month, year);
    if (day > maxDay) day = maxDay;

    return std::make_tuple(year, month, day);
}

int DATE::compareDate(const std::tuple <int, int, int> &date1,const std::tuple <int, int, int> &date2){
    int day1 = std::get<2>(date1), month1 = std::get<1>(date1), year1 = std::get<0>(date1);
    int day2 = std::get<2>(date2), month2 = std::get<1>(date2), year2 = std::get<0>(date2);
    if(year1>year2){
        return 1;
    }else if(year1<year2){
        return -1;
    }
    if(month1>month2){
        return 1;
    }else if(month1<month2){
        return -1;
    }
    if(day1>day2){
        return 1;
    }else if(day1<day2){
        return -1;
    }
    return 0;
}

std::string DATE::dateStr(const std::tuple<int, int, int>& d) {
    return std::to_string(std::get<0>(d)) + "/" + std::to_string(std::get<1>(d)) + "/" + std::to_string(std::get<2>(d));
}