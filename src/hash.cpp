
#include "../include/hash.h"

// AI03

int HASH::hash1(const std::string& s) const {
    const long long base = 2027;
    const long long MOD = 134627215;
    long long result = 135246;
    for (unsigned char c : s) {
        result = ((result * c % MOD * base % MOD) ^ (c * c % MOD * base % MOD)) % MOD;
    }
    return result;
}

int HASH::hash2(const std::string& s) const {
    const long long base = 3917;
    const long long MOD = 124265788;
    long long result = 642831;
    for (unsigned char c : s) {
        result = ((result ^ c) * base % MOD + c * c % MOD + base) % MOD;
    }
    return result;
}

int HASH::hash3(const std::string& s) const {
    const long long base = 35171;
    const long long MOD = 135164689;
    long long result = 134652;
    for (unsigned char c : s) {
        result = (((result << 11) % MOD) ^ (c << 7)) % MOD * ((result ^ base) % MOD) % MOD;
    }
    return result;
}

std::tuple <int, int, int> HASH::Hash(const std::string &s) const {
    return std::make_tuple(hash1(s), hash2(s), hash3(s));
}

HASH hasher;