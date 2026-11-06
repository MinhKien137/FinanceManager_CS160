#include "../include/bst.h"

// node of BST_DATE
BST_DATE::node::node() {
    Left = Right = nullptr;
}

BST_DATE::node::node(const Object &VAL) {
    date = VAL.date;
    money = VAL.money;
    Left = Right = nullptr;
}

// features of BST_DATE
BST_DATE::BST_DATE() {
    root = nullptr;
}

void BST_DATE::Add(node *cur, node *NEW) {
    if (cur == nullptr) {
        cur = NEW;
        return;
    }

    cur->money += NEW->money;

    if (cur->date == NEW->date) return;

    if (cur->date < NEW->date) {
        if (cur->Right == nullptr) {
            cur->Right = NEW;
        } else {
            Add(cur->Right, NEW);
        }
    } else {
        if (cur->Left == nullptr) {
            cur->Left = NEW;
        } else {
            Add(cur->Left, NEW);
        }
    }
}

void BST_DATE::ADD(const Object &obj) {
    node *NEW = new node(obj);
    if (root == nullptr) {
        root = NEW;
    } else {
        Add(root, NEW);
    }
}

long long BST_DATE::get(const std::tuple <int, int, int> target, node *cur) {
    if (cur == nullptr) return 0ll;
    if (cur->date <= target) return cur->money;

    if (cur->date > target) {
        return get(target, cur->Left);
    } else {
        return cur->money + (cur->Left == nullptr ? 0ll : cur->Left->money) + get(target, cur->Right);
    }
}

long long BST_DATE::GetRange(const std::tuple <int, int, int> date1, const std::tuple <int, int, int> date2) {
    return get(date2, root) - get(DATE::LastDay(date1), root);
}

// node of BST_KEY
BST_KEY::node::node() {
    Left = Right = nullptr;
}

BST_KEY::node::node(const Object &VAL) {
    val = VAL;
    Left = Right = nullptr;
}

std::tuple <int, int, int> BST_KEY::node::KEY () {
    return val.key;
}

// feature of BST_KEY
BST_KEY::BST_KEY() {
    root = nullptr;
}

void BST_KEY::Add(node *cur, node *NEW) {
    if (cur == nullptr) {
        cur = NEW;
        return;
    }

    if (cur->KEY() == NEW->KEY()) {
        cur->val.date = NEW->val.date;
        cur->val.money += NEW->val.money;
        cur->DateTree.ADD(NEW->val);
        return;
    }

    if (cur->KEY() < NEW->KEY()) {
        if (cur->Right == nullptr) {
            cur->Right = NEW;
        } else {
            Add(cur->Right, NEW);
        }
    } else {
        if (cur->Left == nullptr) {
            cur->Left = NEW;
        } else {
            Add(cur->Left, NEW);
        }
    }
}

void BST_KEY::ADD(const Object &obj) {
    node *NEW = new node(obj);
    if (root == nullptr) {
        root = NEW;
    } else {
        Add(root, NEW);
    }
}

BST_KEY::node *BST_KEY::TARGET(const std::tuple <int, int, int> target, node *cur) {
    if (cur == nullptr) return nullptr;

    if (cur->KEY() == target) {
        return cur;
    }

    if (cur->KEY() > target) {
        return TARGET(target, cur->Left);
    } else {
        return TARGET(target, cur->Right);
    }
}

Object BST_KEY::get(const std::tuple <int, int, int> target, node *cur) {
    node *Node = TARGET(target, root);
    if (Node == nullptr) return Trash();
    else return Node->val;
}

long long BST_KEY::GetRange(const std::tuple <int, int, int> target, const std::tuple <int, int, int> date1, const std::tuple <int, int, int> date2) {
    node *Node = TARGET(target, root);
    return Node->DateTree.GetRange(date1, date2);
}