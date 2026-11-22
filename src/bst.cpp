#include "../include/bst.h"

// node of BST_DATE
BST_DATE::node::node() {
    money = sum = 0;
    child[0] = child[1] = nullptr;
}

// features of BST_DATE
BST_DATE::BST_DATE() {
    root = new node();
    num = 0;
}

long long BST_DATE::SUM(node *t) {
    if (t == nullptr) return 0ll;
    return t->sum;
}

int BST_DATE::EncodeDate(tp date) {
    int ret = 0;


    for (int i = 13; i >= 0; --i) {
        ret = (ret << 1 | (std::get<0>(date) >> i & 1));
    }

    for (int i = 3; i >= 0; --i) {
        ret = (ret << 1 | (std::get<1>(date) >> i & 1));
    }

    for (int i = 4; i >= 0; --i) {
        ret = (ret << 1 | (std::get<2>(date) >> i & 1));
    }

    return ret;
}

void BST_DATE::Add(int DateCode, long long money) {
    node *cur = root;
    for (int i = 22; i >= 0; --i) {
        int c = DateCode >> i & 1;

        if (cur->child[c] == nullptr) {
            cur->child[c] = new node();
        }

        cur = cur->child[c];
        cur->sum += money;
    }
    cur->money += money;
}

void BST_DATE::ADD(const Object &obj) {
    Add(EncodeDate(obj.date), obj.money);
}

long long BST_DATE::get(const tp target) {
    long long ans = 0;
    int code = EncodeDate(target);
    node *cur = root;

    for (int i = 22; i >= 0; --i) {
        int c = code >> i & 1;

        if (c == 1) {
            ans += SUM(cur->child[0]);
        }

        cur = cur->child[c];

        if (cur == nullptr) break;
    }
    ans += SUM(cur);

    return ans;
}

long long BST_DATE::GetRange(const tp date1, const tp date2) {
    return get(date2) - get(DATE::LastDay(date1));
}

// ------------------------------------------------------------------------------------------------------------ //
// ------------------------------------------------------------------------------------------------------------ //
// ------------------------------------------------------------------------------------------------------------ //

// node of BST_KEY
BST_KEY::node::node() {
    Left = Right = nullptr;
}

BST_KEY::node::node(const Object &VAL) {
    val = VAL;
    DateTree.ADD(VAL);
    Left = Right = nullptr;
}

tp BST_KEY::node::KEY () {
    return val.key;
}

// feature of BST_KEY
BST_KEY::BST_KEY() {
    root = nullptr;
}

void BST_KEY::Add(node *&cur, node *NEW) {
    if (cur == nullptr) {
        cur = NEW;
        return;
    }

    if (cur->KEY() == NEW->KEY()) {
        cur->val.date = NEW->val.date;
        cur->val.money += NEW->val.money;
        cur->DateTree.ADD(NEW->val);
        delete NEW;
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

BST_KEY::node *BST_KEY::TARGET(const tp target, node *cur) {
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

Object BST_KEY::get(const tp target) {
    node *Node = TARGET(target, root);
    if (Node == nullptr) return Trash();
    else return Node->val;
}

long long BST_KEY::GetRange(const tp target, const tp date1, const tp date2) {
    node *Node = TARGET(target, root);
    if(Node == nullptr) return 0ll;
    return Node->DateTree.GetRange(date1, date2);
}