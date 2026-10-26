
#include "../include/hash.h"

int hash1(const std::string& s) {
    const int base = 2027;
    const int MOD = 134627215;
    long long result = 135246;
    for (unsigned char c : s) {
        result =  ((result*c*base)^(c*c)*base) % MOD;
    }
    return result;
}

int hash2(const std::string& s) {
    const int base = 3917;
    const int MOD = 124265788;
    long long result = 642831;
    for (unsigned char c : s) {
        result = ((result^c)*base + c*c+ base)%MOD;
    }
    return result;
}

int hash3(const std::string& s) {
    const int base = 35171;
    const int MOD = 135164689;
    long long result = 134652;
    for (unsigned char c : s) {
        result = (((result<<11)^(c<<7))*(result^base))%MOD;
    }
    return result;
}

tripleHash::tripleHash(const std::string& s)
    : h1(hash1(s)),
      h2(hash2(s)),
      h3(hash3(s))
{}

bool tripleHash::compareHash(const tripleHash& other) const {
    return h1 == other.h1
        && h2 == other.h2
        && h3 == other.h3;
}
