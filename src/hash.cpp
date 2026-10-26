
#include "../include/hash.h"

long long hash1(const std::string& s) {
    const long long base = 29;
    const long long MOD = 1000000007LL;
    long long result = 0;
    for (unsigned char c : s) {
        result = (result * base + 18 * c + 2) % MOD;
    }
    return result;
}

long long hash2(const std::string& s) {
    const long long base = 21;
    const long long MOD = 1000000007LL;
    long long result = 0;
    for (unsigned char c : s) {
        result = (result * base + 21 * c + 7) % MOD;
    }
    return result;
}

long long hash3(const std::string& s) {
    const long long base = 36;
    const long long MOD = 1000000007LL;
    long long result = 0;
    for (unsigned char c : s) {
        result = (result * base + 2 * c * c + 9) % MOD;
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
