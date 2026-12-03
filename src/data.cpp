#include "../include/data.h"

#include <iostream>

template <typename T> void DATA::WriteData(const T &a, std::ofstream &out) {
    out.write(reinterpret_cast<const char*>(&a), sizeof(a));
}

template <typename T> void DATA::ReadData(T &a, std::ifstream &inp) {
    inp.read(reinterpret_cast<char*>(&a), sizeof(a));
}

void DATA::WriteString(const std::string &s, std::ofstream &out) {
    uint32_t sz = s.size();
    WriteData(sz, out);
    out.write(s.data(), sz);
}

void DATA::ReadString(std::string &s, std::ifstream &inp) {
    uint32_t sz = 0;
    ReadData(sz, inp);
    if (!inp) {
        s.clear();
        return;
    }
    s.resize(sz);
    inp.read(s.data(), sz);
}

void WRITE::WriteObject(const Object &o, std::ofstream &out) {
    DATA::WriteData(o.date, out);
    DATA::WriteData(o.key, out);
    DATA::WriteString(o.name, out);
    DATA::WriteData(o.money, out);
    DATA::WriteString(o.walletId, out);
    DATA::WriteString(o.description, out);
    DATA::WriteData(o.type, out);
}

void WRITE::WriteReccuring(const RecurringRecord &record, std::ofstream &out) {
    DATA::WriteData(record.StartDate, out);
    DATA::WriteData(record.EndDate, out);
    DATA::WriteData(record.LastDate, out);
    DATA::WriteData(record.amount, out);
    DATA::WriteString(record.name, out);
    DATA::WriteData(record.key, out);
    DATA::WriteString(record.walletName, out);   // new
    DATA::WriteString(record.description, out);  // new
    DATA::WriteData(record.originDay, out);       // new
    DATA::WriteData(record.doneMonths, out);      // new
}

void WRITE::WriteAccount(const ACCOUNT &acc, std::ofstream &out) {
    DATA::WriteString(acc.name, out);
    DATA::WriteString(acc.password, out);
}

void READ::ReadObject(Object &o, std::ifstream &inp) {
    DATA::ReadData(o.date, inp);
    DATA::ReadData(o.key, inp);
    DATA::ReadString(o.name, inp);
    DATA::ReadData(o.money, inp);
    DATA::ReadString(o.walletId, inp);
    DATA::ReadString(o.description, inp);
    DATA::ReadData(o.type, inp);
}

void READ::ReadReccuring(RecurringRecord &record, std::ifstream &inp) {
    DATA::ReadData(record.StartDate, inp);
    DATA::ReadData(record.EndDate, inp);
    DATA::ReadData(record.LastDate, inp);
    DATA::ReadData(record.amount, inp);
    DATA::ReadString(record.name, inp);
    DATA::ReadData(record.key, inp);
    DATA::ReadString(record.walletName, inp);   // new
    DATA::ReadString(record.description, inp);  // new
    DATA::ReadData(record.originDay, inp);       // new
    DATA::ReadData(record.doneMonths, inp);      // new
}

void READ::ReadAccount(ACCOUNT &acc, std::ifstream &inp) {
    DATA::ReadString(acc.name, inp);
    DATA::ReadString(acc.password, inp);
}