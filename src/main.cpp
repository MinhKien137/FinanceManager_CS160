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
    bool isFirst = true;
    while (true){
        if (!isFirst){
            std::cout << "\n" << "Returning to wallet menu. Enter 8 to end the transaction session." << "\n\n";
        }
        std::string currentWallet = promptWalletSession();
        if (currentWallet.empty()){
            std::cout << "Ending transaction session." << "\n";
            break;
        }
        bool switchWallet = promptWalletMenu(recurring, currentWallet);
        if (!switchWallet){
            std::cout << "\n" << "Ending transaction session." << "\n\n";
            break;
        }
        isFirst = false;
    }
    return 0;
}