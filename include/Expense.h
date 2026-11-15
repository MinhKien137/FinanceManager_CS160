#pragma once


#include "object.h"
#include "Income.h"

#include <string>
#include <tuple>

class Expense{
private:
    std::string id;
    std::string walletId;
    std::string categoryId;
    std::tuple <int, int, int> date;
    long long amount;
    std::string description;

public:
    Expense();
    Expense(const std::string &ID, const std::string &SOURCEID, const std::string &CATEGORYID, const std::tuple <int, int, int> &DATE, long long AMOUNT, const std::string &DESCRIPTION);
    ~Expense();

    std::string getId() const;
    std::string getWalletId() const;
    std::string getCategoryId() const;
    std::tuple <int, int, int> getDate() const;
    long long getAmount() const;
    std::string getDescription() const;

    void setSourceId(const std::string &SOURCEID);
    void setCategoryId(const std::string &CATEGORYID);
    void setDate(const Date &DATE);
    void setAmount(long long AMOUNT);
    void setDescription(const std::string &DESCRIPTION);

    void printExpense() const;

    Object toObject() const;
};