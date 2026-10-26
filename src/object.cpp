#include "../include/object.h"

Object::Object() {
    date = key = std::make_tuple(0, 0, 0);
    name = "";
    money = 0ll;
}

Object Trash() {
    Object ret;
    ret.name = "NOVALUE";
    ret.money = std::numeric_limits<long long>::min();
    return ret;
}