#include "../include/object.h"

Object::Object() {
    date = key = std::make_tuple(0, 0, 0);
    name = "";
    money = 0ll;
    id = "";
    walletId = "";
    SourceOrCategoryId = "";
    description = "";
    type=-1;
}

Object::Object(std::tuple <int, int, int> date, const std::string name, long long money, const std::string id, const std::string walletId, const std::string SourceOrCategoryId, const std::string description, int type) {
    this->date = date;
    this->key = std::make_tuple(0, 0, 0);
    this->name = name;
    this->money = money;
    this->id = id;
    this->walletId = walletId;
    this->SourceOrCategoryId = SourceOrCategoryId;
    this->description = description;
    this->type = type;
}

Object Trash() {
    Object ret;
    ret.name = "NOVALUE";
    ret.money = std::numeric_limits<long long>::min();
    ret.id = "NOVALUE";
    ret.walletId = "NOVALUE";
    ret.SourceOrCategoryId = "NOVALUE";
    ret.description = "NOVALUE";
    ret.type = -1;
    return ret;
}

bool IsIncome(const Object& obj) {
    return obj.type == 1;
}

bool IsExpense(const Object& obj) {
    return obj.type == 2;
}
