#pragma once

#include <iostream>
#include <tuple>

// easier way to use tuple
// use to debug or check values

namespace TUPLE {
    int Size(const std::tuple <int, int, int> tp);

    void PrintTuple(const std::tuple <int, int, int> &tp);
};