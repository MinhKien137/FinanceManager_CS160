#include "../include/object.h"

Object::Object() {
    date = WalletKey = SourceKey = std::make_tuple(0, 0, 0);
    name = "";
    money = 0ll;
    walletId = "";
    description = "";
    type=-1;
}

Object::Object(std::tuple <int, int, int> date, const std::string name, long long money, const std::string walletId, const std::string description, int type) {
    this->date = date;
    this->SourceKey = hasher.Hash(name);
    this->WalletKey = hasher.Hash(walletId);
    this->name = name;
    this->money = money;
    this->walletId = walletId;
    this->description = description;
    this->type = type;
}

Object Trash() {
    Object ret;
    ret.name = "NOVALUE";
    ret.money = std::numeric_limits<long long>::min();
    ret.walletId = "NOVALUE";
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
