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
#include "../include/array.h"
#include "../include/startup_music.h"

BST_KEY walletsTree, incomeTree, expenseTree;
BST_DATE allTransactionTree;
TransactionManager manager;

int main() {
    StartupMusic music;
    if (!music.play(L"assets\\music\\startup.mp3")) {
        std::cerr << "Failed to play startup music." << std::endl;
    }

    recurringTransactionManager recurring(manager);
    recurring.loadRecurringRules();
    bool isFirst = true;
    while (true){
        if (!isFirst){
            std::cout << "Returning to wallet menu. Enter 4 to end the transaction session." << "\n";
        }
        std::string currentWallet = promptWalletSession();
        if (currentWallet.empty()){
            std::cout << "Ending transaction session." << "\n";
            break;
        }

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
/* Co cach nao de UI tu clear khi chuyen sang 1 tinh nang moi khong?
   Khi nhap mat khau thi lam the nao de hien thi dau * thay vi hien thi ky tu thuc su?
*/