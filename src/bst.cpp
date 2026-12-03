#include "../include/bst.h"

// node of BST_DATE
BST_DATE::node::node() {
    TotalInc = TotalExp = 0ll;
    child[0] = child[1] = nullptr;
}

// features of BST_DATE
BST_DATE::BST_DATE() {
    root = new node();
    num = 0;
}

BST_DATE::~BST_DATE() {
    DELETEALL(root);
}

long long BST_DATE::INC(node *t) {
    if (t == nullptr) return 0ll;
    return t->TotalInc;
}

long long BST_DATE::EXP(node *t) {
    if (t == nullptr) return 0ll;
    return t->TotalExp;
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
        
        if (money > 0) {
            cur->TotalInc += money;
        } else {
            cur->TotalExp -= money;
        }
    }
}

void BST_DATE::ADD(const Object &obj) {
    if (obj.type == 0) return;   // opening balance is not income/expense
    Add(EncodeDate(obj.date), obj.money);
}

long long BST_DATE::get(const tp target, bool type) {
    long long ans = 0;
    int code = EncodeDate(target);
    node *cur = root;

    for (int i = 22; i >= 0; --i) {
        int c = code >> i & 1;

        if (c == 1) {
            if (type) ans += INC(cur->child[0]);
            else ans += EXP(cur->child[0]);
        }

        cur = cur->child[c];

        if (cur == nullptr) break;
    }
    
    if (type) ans += INC(cur);
    else ans += EXP(cur);

    return ans;
}

long long BST_DATE::GetRange(const tp date1, const tp date2, bool type) {
    if(DATE::compareDate(date1, date2) > 0) {
        return 0ll;
    }
    if(DATE::compareDate(date1, std::make_tuple(0,1,1)) <= 0 ) {
        return get(date2, type); // Check if the start date is before 1/1/0
    }
    return get(date2, type) - get(DATE::LastDay(date1), type);
}

void BST_DATE::DELETEALL(node *cur) {
    if (cur == nullptr) return;
    DELETEALL(cur->child[0]);
    DELETEALL(cur->child[1]);
    delete cur;
}

void BST_DATE::DeleteAll() {
    DELETEALL(root);
    root = new node();
    num = 0;
}

void BST_DATE::Remove(int DateCode, long long money) {
    if(root == nullptr) return;
    node *check = root;
    for (int i = 22; i >= 0; --i) {
        int c = DateCode >> i & 1;
        if(check->child[c] == nullptr) return;
        check = check->child[c]; // Check to ensure that dont delete to the ancestor node 
    }
    node *cur = root;
    for (int i = 22; i >= 0; --i){
        int c = DateCode >> i & 1;

        cur = cur->child[c];

        if (money > 0) {
            cur->TotalInc -= money;
        } else {
            cur->TotalExp += money;
        }
    }
}

void BST_DATE::REMOVE(const Object &obj) {
    if (obj.type == 0) return;
    Remove(EncodeDate(obj.date), obj.money);
}

std::pair<long long, long long> BST_DATE::getTotal() {
    long long inc = INC(root->child[0]) + INC(root->child[1]);
    long long exp = EXP(root->child[0]) + EXP(root->child[1]);
    return {inc, exp}; //Get income and expense of all wallets or income/outcome sources
}

std::pair<long long, long long> BST_DATE::GETTOTAL() {
    return getTotal();
}


// ------------------------------------------------------------------------------------------------------------ //
// ------------------------------------------------------------------------------------------------------------ //
// ------------------------------------------------------------------------------------------------------------ //

// node of BST_KEY
BST_KEY::node::node() {
    Left = Right = nullptr;
    TotalExpense = TotalIncome = 0ll;
}

BST_KEY::node::node(const Object &VAL) {
    val = VAL;
    Left = Right = nullptr;
    TotalIncome = TotalExpense = 0ll;
    DateTree.ADD(val);
    if (VAL.type != 0) {
        if (VAL.money > 0) TotalIncome += VAL.money;
        else TotalExpense -= VAL.money;
    }
    
}

tp BST_KEY::node::KEY () {
    return val.key;
}

// feature of BST_KEY
BST_KEY::BST_KEY() {
    root = nullptr;
}

BST_KEY::~BST_KEY() {
    DELETEALL(root);
}

void BST_KEY::Add(node *&cur, node *NEW) {
    if (cur == nullptr) {
        cur = NEW;
        return;
    }

    if (cur->KEY() == NEW->KEY()) {
        cur->val.date = NEW->val.date;
        cur->val.money += NEW->val.money;
        cur->TotalIncome += NEW->TotalIncome;
        cur->TotalExpense += NEW->TotalExpense;
        cur->DateTree.ADD(NEW->val);
        NEW->DateTree.DeleteAll();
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

long long BST_KEY::GetRange(const tp target, const tp date1, const tp date2, const bool type) {
    node *Node = TARGET(target, root);
    if(Node == nullptr) return 0ll;
    return Node->DateTree.GetRange(date1, date2, type);
}

void BST_KEY::DELNODE(node *cur, node *par) {
    cur->DateTree.DeleteAll();
    if (par->Left == cur) par->Left = nullptr;
    else par->Right = nullptr;
    if (cur->Left != nullptr) Add(root, cur->Left);
    if (cur->Right != nullptr) Add(root, cur->Right);
    delete cur;
}

void BST_KEY::DELETENODE(const tp target, node *cur) {
    if (cur == nullptr) return;

    if (cur->Left != nullptr && cur->Left->KEY() == target) {
        DELNODE(cur->Left, cur);
        return;
    } else if (cur->Right != nullptr && cur->Right->KEY() == target) {
        DELNODE(cur->Right, cur);
        return;
    } else {
        if (cur->KEY() == target) {
            node* tempLeft  = cur->Left;
            node* tempRight = cur->Right;
            delete cur;
            root = nullptr;
            if (tempLeft)  Add(root, tempLeft);
            if (tempRight) Add(root, tempRight);
            return;
        }
    }

    if (cur->KEY() > target) {
        DELETENODE(target, cur->Left);
    } else {
        DELETENODE(target, cur->Right);
    }
}

void BST_KEY::DeleteNode(const tp target) {
    DELETENODE(target, root);
}

void BST_KEY::DELETEALL(node *cur) {
    if (cur == nullptr) return;
    DELETEALL(cur->Left);
    DELETEALL(cur->Right);
    cur->DateTree.DeleteAll();
    delete cur;
}

void BST_KEY::DeleteAll() {
    DELETEALL(root);
    root = nullptr;
}

void BST_KEY::RemoveTransaction(const tp &target, const Object &obj) {
    node *Node = TARGET(target, root);
    if(Node == nullptr) return;
    Node->val.money -= obj.money;
    if (obj.money > 0) {
        Node->TotalIncome -= obj.money;
    } else {
        Node->TotalExpense += obj.money;
    }
    Node->DateTree.REMOVE(obj);
}

bool BST_KEY::UpdateInfo(const tp &target, const std::string &newDescription) {
    node *Node = TARGET(target, root);
    if(Node == nullptr) return false;
    Node->val.description = newDescription;
    return true;
}

void BST_KEY::CollectAll(node *cur, DEQUE<Object> &List) {
    if (cur == nullptr) return;
    CollectAll(cur->Left, List);
    List.PushBack(cur->val);
    CollectAll(cur->Right, List);
}

void BST_KEY::GetAll(DEQUE<Object> &List) {
    CollectAll(root, List); // Get the list of all wallets or income/outcome sources 
}