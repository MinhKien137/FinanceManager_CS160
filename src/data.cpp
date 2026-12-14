#include "../include/data.h"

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
    s.resize(sz);
    inp.read(s.data(), sz);
}

void DATA::WriteTuple(const std::tuple <int, int, int> &tp, std::ofstream &out) {
    WriteData(std::get<0>(tp), out);
    WriteData(std::get<1>(tp), out);
    WriteData(std::get<2>(tp), out);
}

void DATA::ReadTuple(std::tuple <int, int, int> &tp, std::ifstream &inp) {
    ReadData(std::get<0>(tp), inp);
    ReadData(std::get<1>(tp), inp);
    ReadData(std::get<2>(tp), inp);
}

void WRITE::WriteObject(const Object &o, std::ofstream &out) {
    DATA::WriteTuple(o.date, out);
    DATA::WriteTuple(o.WalletKey, out);
    DATA::WriteTuple(o.SourceKey, out);
    DATA::WriteString(o.name, out);
    DATA::WriteData(o.money, out);
    DATA::WriteString(o.walletId, out);
    DATA::WriteString(o.description, out);
    DATA::WriteData(o.type, out);
}

void WRITE::WriteReccuring(const RecurringRecord &record, std::ofstream &out) {
    DATA::WriteTuple(record.StartDate, out);
    DATA::WriteTuple(record.EndDate, out);
    DATA::WriteTuple(record.LastDate, out);
    DATA::WriteData(record.amount, out);
    DATA::WriteString(record.name, out);
    DATA::WriteTuple(record.key, out);
    DATA::WriteString(record.walletName, out);
    DATA::WriteString(record.description, out);
    DATA::WriteData(record.originDay, out);
    DATA::WriteData(record.doneMonths, out);
}

void WRITE::WriteAccount(const ACCOUNT &acc, std::ofstream &out) {
    DATA::WriteString(acc.name, out);
    DATA::WriteTuple(acc.password, out);
}

// ------------------------------------------------------------------------------
// ------------------------------------------------------------------------------
// ------------------------------------------------------------------------------

void READ::ReadObject(Object &o, std::ifstream &inp) {
    DATA::ReadData(std::get<0>(o.date), inp);
    DATA::ReadData(std::get<1>(o.date), inp);
    DATA::ReadData(std::get<2>(o.date), inp);

    DATA::ReadData(std::get<0>(o.WalletKey), inp);
    DATA::ReadData(std::get<1>(o.WalletKey), inp);
    DATA::ReadData(std::get<2>(o.WalletKey), inp);

    DATA::ReadData(std::get<0>(o.SourceKey), inp);
    DATA::ReadData(std::get<1>(o.SourceKey), inp);
    DATA::ReadData(std::get<2>(o.SourceKey), inp);

    DATA::ReadString(o.name, inp);
    DATA::ReadData(o.money, inp);
    DATA::ReadString(o.walletId, inp);
    DATA::ReadString(o.description, inp);
    DATA::ReadData(o.type, inp);
}

void READ::ReadReccuring(RecurringRecord &record, std::ifstream &inp) {
    DATA::ReadTuple(record.StartDate, inp);
    DATA::ReadTuple(record.EndDate, inp);
    DATA::ReadTuple(record.LastDate, inp);
    DATA::ReadData(record.amount, inp);
    DATA::ReadString(record.name, inp);
    DATA::ReadTuple(record.key, inp);
    DATA::ReadString(record.walletName, inp);
    DATA::ReadString(record.description, inp);
    DATA::ReadData(record.originDay, inp);
    DATA::ReadData(record.doneMonths, inp);
}

void READ::ReadAccount(ACCOUNT &acc, std::ifstream &inp) {
    DATA::ReadString(acc.name, inp);
    DATA::ReadTuple(acc.password, inp);
}