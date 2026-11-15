#pragma once


#include "object.h"
#include "Expense.h"

#include <string>
#include <tuple>

class Income{
private:
    std::string id;
    std::string sourceId;
    std::string walletId;
    std::tuple <int, int, int> date;
    long long amount;
    std::string description;
    
public:
    Income();
    Income(const std::string &ID, const std::string &SOURCEID, const std::string &WALLETID, const std::tuple <int, int, int> &DATE, long long AMOUNT, const std::string &DESCRIPTION);
    ~Income();

    std::string getId() const;
    std::string getSourceId() const;
    std::string getWalletId() const;
    std::tuple <int, int, int> getDate() const;
    long long getAmount() const;
    std::string getDescription() const;

    void setSourceId(const std::string &SOURCEID);
    void setWalletId(const std::string &WALLETID);
    void setDate(const Date &DATE);
    void setAmount(long long AMOUNT);
    void setDescription(const std::string &DESCRIPTION);

    void printIncome() const;

    Object toObject() const;
};