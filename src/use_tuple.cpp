#include "../include/use_tuple.h"

int TUPLE::Size(const std::tuple <int, int, int> tp) {
    return std::tuple_size<decltype(tp)>::value;
}

void TUPLE::PrintTuple(const std::tuple <int, int, int> &tp) {
    std::cout << std::get<0>(tp) << " " << std::get<1>(tp) << " " << std::get<2>(tp) << "\n";
}