#include <iostream>
#include <string>
#include <tuple>

#include "../include/recurringTransactionManager.h"
#include "../include/TransactionManager.h"
#include "../include/wallet_session.h"
#include "../include/object.h"
#include "../include/deque.h"
#include "../include/date.h"
#include "../include/hash.h"
#include "../include/data.h"
#include "../include/bst.h"

BST_KEY walletsTree, incomeTree, expenseTree;
BST_DATE allTransactionTree;
TransactionManager manager;

int main() {
    recurringTransactionManager recurring(manager);
    while (true){
        std::string currentWallet = promptWalletSession();
        if (currentWallet.empty()){
            break;
        }
        bool switchWallet = promptWalletMenu(recurring, currentWallet);
        if (!switchWallet){
            break;
        }
    }
    return 0;
}