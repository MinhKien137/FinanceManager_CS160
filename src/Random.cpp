#include "../include/Random.h"

long long rand(long long l, long long r) {
    return l + std::chrono::steady_clock::now().time_since_epoch().count() % (r - l + 1);
}

long long RAND() {
    long long l = rand(1, (long long)1e18);
    long long r = rand(1, (long long)1e18);
    if (l > r) {
        long long tmp = l;
        l = r;
        r = tmp;
    }
    return rand(l, r);
}