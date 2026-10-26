
#pragma once

#include <string>

int hash1(const std::string& s);
int hash2(const std::string& s);
int hash3(const std::string& s);

struct tripleHash {
    int h1{};
    int h2{};
    int h3{};

    explicit tripleHash(const std::string& s);
    bool compareHash(const tripleHash& other) const;
};
