#pragma once

#include <fstream>
#include <cstdint>
#include <string>
#include <tuple>

#include "recurringTransactionManager.h"
#include "wallet_session.h"
#include "object.h"

namespace DATA {
    template <typename T> void WriteData(const T &a, std::ofstream &out);
    template <typename T> void ReadData(T &a, std::ifstream &inp);

    void WriteString(const std::string &s, std::ofstream &out);
    void ReadString(std::string &s, std::ifstream &inp);

    void WriteTuple(const std::tuple <int, int, int> &tp, std::ofstream &out);
    void ReadTuple(std::tuple <int, int, int> &tp, std::ifstream &inp);
}

namespace WRITE {
    void WriteObject(const Object &o, std::ofstream &out);
    void WriteReccuring(const RecurringRecord &record, std::ofstream &out);
    void WriteAccount(const ACCOUNT &acc, std::ofstream &out);
}

namespace READ {
    void ReadObject(Object &o, std::ifstream &inp);
    void ReadReccuring(RecurringRecord &record, std::ifstream &inp);
    void ReadAccount(ACCOUNT &acc, std::ifstream &inp);
}