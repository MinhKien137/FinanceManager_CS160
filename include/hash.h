
#pragma once

#include <string>

long long hash1(const std::string& s);
long long hash2(const std::string& s);
long long hash3(const std::string& s);

struct tripleHash {
    long long h1{};
    long long h2{};
    long long h3{};

    explicit tripleHash(const std::string& s);
    bool compareHash(const tripleHash& other) const;
};
