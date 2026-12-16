#include <iostream>
#include <string>
#include <tuple>

#include "../include/recurringTransactionManager.h"
#include "../include/TransactionManager.h"
#include "../include/wallet_session.h"
#include "../include/startup_music.h"
#include "../include/account.h"
#include "../include/object.h"
#include "../include/deque.h"
#include "../include/array.h"
#include "../include/date.h"
#include "../include/hash.h"
#include "../include/data.h"
#include "../include/bst.h"

BST_KEY walletsTree, incomeTree, expenseTree;
BST_DATE allTransactionTree;
TransactionManager manager;
std::string currentWallet;
std::tuple <int, int, int> currentWalletKey;

int main() {
    StartupMusic music;
    if (!music.play(L"assets\\music\\startup.mp3")) {
        std::cerr << "Failed to play startup music." << std::endl;
    }

    recurringTransactionManager recurring(manager);
    recurring.loadRecurringRules();
    recurring.loadRecurringHistory();
    bool isFirst = true;
    while (true){
        if (!isFirst){
            std::cout << "Returning to session menu. Enter 4 to end the transaction session." << "\n";
        }
        currentWallet = promptWalletSession();
        if (currentWallet.empty()){
            std::cout << "Ending transaction session." << "\n";
            break;
        }
        currentWalletKey = hasher.Hash(currentWallet);

        tp currentDate = DATE::getCurrentDate();
        recurring.checkAllIncomeTransaction(currentDate);
        recurring.checkAllExpenseTransaction(currentDate);

        bool switchWallet = promptWalletMenu(recurring, currentWallet);
        if (!switchWallet){
            std::cout << "Ending transaction session." << "\n";
            break;
        }
        isFirst = false;
    }
    return 0;
}