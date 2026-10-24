#include "../include/bst.h"

// A node of BST
Node::Node() {
    key = std::make_tuple(0, 0, 0);
    name = "";
    money = 0ll;
    Left = Right = nullptr;
}

bool Node::operator < (const Node &o) const {
    return key < o.key;
}

Node::Node(const std::tuple <int, int, int> &KEY, const std::string &NAME, const long long &MONEY) {
    key = KEY;
    name = NAME;
    money = MONEY;
    Left = Right = nullptr;
}

// BST
BST::BST() {
    root = nullptr;
}

void BST::Add(Node *NEW, Node *cur) {
    if (NEW->key == cur->key) {
        cur->money += NEW->money;
        return;
    }

    if (cur > NEW) {
        if (cur->Right == nullptr) cur->Right = NEW;
        else Add(NEW, cur->Right);
    } else {
        if (cur->Left == nullptr) cur->Left = NEW;
        else Add(NEW, cur->Left);
    }
}

void BST::AddNode(Node *NEW) {
    if (root == nullptr) {
        root = NEW;
    } else {
        Add(NEW, root);
    }
}