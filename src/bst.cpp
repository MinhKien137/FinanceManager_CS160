#include "../include/bst.h"

// node of BST_DATE
BST_DATE::node::node() {
    money = sum = 0;
    Left = Right = nullptr;
}

BST_DATE::node::node(const Object &VAL) {
    date = VAL.date;
    sum = money = VAL.money;
    Left = Right = nullptr;
}

// features of BST_DATE
BST_DATE::BST_DATE() {
    root = nullptr;
    num = 0;
}

void BST_DATE::Add(node *cur, node *NEW) {
    if (cur == nullptr) {
        cur = NEW;
        return;
    }

    cur->sum += NEW->money;

    if (cur->date == NEW->date) {
        cur->money += NEW->money;
        return;
    }

    if (cur->date < NEW->date) {
        if (cur->Right == nullptr) {
            cur->Right = NEW;
            ++num;
        } else {
            Add(cur->Right, NEW);
        }
    } else {
        if (cur->Left == nullptr) {
            cur->Left = NEW;
            ++num;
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

    if (num == 1000) {
        rebuild();
        num = 0;
    }
}

long long BST_DATE::get(const std::tuple <int, int, int> target, node *cur) {
    if (cur == nullptr) return 0ll;

    if (cur->date > target) {
        return get(target, cur->Left);
    } else {
        return cur->money + (cur->Left == nullptr ? 0ll : cur->Left->money) + get(target, cur->Right);
    }
}

long long BST_DATE::GetRange(const std::tuple <int, int, int> date1, const std::tuple <int, int, int> date2) {
    return get(date2, root) - get(DATE::LastDay(date1), root);
}

void BST_DATE::BrowseAll(DEQUE < std::pair < std::tuple <int, int, int>, long long> > &q, node *cur) {
    if (cur->Left != nullptr) BrowseAll(q, cur->Left);
    if (cur->Right != nullptr) BrowseAll(q, cur->Right);
    q.PushBack(std::make_pair(cur->date, cur->money));
    delete cur;
}

void BST_DATE::rebuild() {
    DEQUE < std::pair < std::tuple <int, int, int>, long long> > q;
    BrowseAll(q, root);
    root = nullptr;
    while (!q.IsEmpty()) {
        if (RAND() % 2 == 1) {
            node *NEW = new node();
            NEW->date = q.Front().first;
            NEW->money = q.Front().second;
            Add(root, NEW);
        } else {
            q.PushBack(q.Front());
            q.PopFront();
        }
    }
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

Object BST_KEY::get(const std::tuple <int, int, int> target) {
    node *Node = TARGET(target, root);
    if (Node == nullptr) return Trash();
    else return Node->val;
}

long long BST_KEY::GetRange(const std::tuple <int, int, int> target, const std::tuple <int, int, int> date1, const std::tuple <int, int, int> date2) {
    node *Node = TARGET(target, root);
    if(Node == nullptr) return 0ll;
    return Node->DateTree.GetRange(date1, date2);
}