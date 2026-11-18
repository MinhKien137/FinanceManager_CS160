#include "../include/wallet_session.h"
#include <iostream>
#include "../include/date.h"

void promptInitWallet(TransactionManager& manager){
    std::string walletName;
    long long initBalance;
    int year, month, day;
    std::cout << "Enter wallet name: ";
    std::cin >> walletName;
    std::cout << "Enter initial balance: ";
    while (!(std::cin >> initBalance ) || initBalance < 0){
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Invalid balance. Please enter initial balance again: ";
    }
    std::cout << "Enter creation date (Year Month Day): ";
    while (true){
        if (std::cin >> year >> month >> day){
            if (month >= 1 && month <= 12 && day >= 1 && day <= DATE::NumDay(month, year)){
                break;
            }
        } 
        else{
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }
        std::cout << "Invalid date. Please enter (Year Month Day) again: ";
    }
    std::tuple<int, int, int> initDate = std::make_tuple(year, month, day);
    manager.initWallets(walletName, initBalance, initDate);
    std::cout << "Wallet [" << walletName << "] initialized successfully" << "\n";
}
