
#pragma once

#include <string>
#include <tuple>

class HASH {
private:
    int hash1(const std::string& s) const;

    int hash2(const std::string& s) const;

    int hash3(const std::string& s) const;

public:
    std::tuple <int, int, int> Hash(const std::string &s) const;
};

extern HASH hasher;
