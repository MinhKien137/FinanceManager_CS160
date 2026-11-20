#include "../include/wallet_session.h"
#include <iostream>
#include <limits>
#include "../include/date.h"

std::tuple<int, int, int> promptDate(){
    int year, month, day;
    std::cout << "Enter date (Year Month Day): ";
    while(true){
        if (std::cin >> year >> month >> day){
            if (month >= 1 && month <= 12 && day >= 1 && day <= DATE::NumDay(month, year)){
                return std::make_tuple(year, month, day);
            }
        }
        else{
            std::cin.clear();
            std::cin.ignore(10000, '\n');
        }
        std::cout << "Invalid date. Please enter (Year Month Day) again: ";
    }
}

std::string promptWalletSession(TransactionManager& manager){
    while (true){
        int option;
        std::cout << "WALLET SESSION" << "\n";
        std::cout << "1. Sign up (Create a new wallet)" << "\n";
        std::cout << "2. Log in (Use an existing wallet)" << "\n";
        std::cout << "Select option (1 or 2): ";
        while (!(std::cin >> option) || (option != 1 && option != 2)){
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid option. Please enter 1 or 2: ";
        }
        std::cin.ignore(10000, '\n');
        std::string walletName;
        if (option == 1){
            std::cout << "SIGN UP (NEW WALLET)" << "\n";
            bool cancelled = false;
            while (true){
                std::cout << "Enter new wallet name (or type 'cancel' to go back): ";
                std::getline(std::cin, walletName);
                if (walletName == "cancel"){
                    cancelled = true;
                    break;
                }
                if (walletName.empty()){
                    std::cout << "Wallet name cannot be empty. Try again." << "\n";
                    continue;
                }
                if (manager.getWalletBalance(walletName) == std::numeric_limits<long long>::min()){
                    break;
                }
                std::cout << "Wallet [" << walletName << "] is already taken. Try another name" << "\n";
            }
            if (cancelled){
                std::cout << "Returning to session menu" << "\n";
                continue;
            }
            long long initBalance;
            std::cout << "Enter initial balance: ";
            while (!(std::cin >> initBalance) || initBalance < 0){
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Invalid balance. Please enter initial balance again (>= 0): ";
            }
            std::cin.ignore(10000, '\n');
            std::tuple<int, int, int> initDate = promptDate();
            manager.initWallets(walletName, initBalance, initDate);
            std::cout << "Wallet [" << walletName << "] created. Logged in successfully." << "\n"; 
            return walletName;
        }
        std::cout << "LOG IN" << "\n";
        std::cout << "Enter wallet name (or type 'cancel' to go back): ";
        std::getline(std::cin, walletName);
        if (walletName == "cancel"){
            std::cout << "Returning to session menu" << "\n";
            continue;
        }
        if (walletName.empty() || manager.getWalletBalance(walletName) == std::numeric_limits<long long>::min()){
            std::cout << "Wallet [" << walletName << "] not found. Please try again or Sign in." << "\n";
            continue;
        }
        std::cout << "Logged in to wallet [" << walletName << "] successfully." << "\n";
        return walletName;
    }
}

void printBalanceInquiry(TransactionManager& manager, const std::string& walletName){
    long long balance = manager.getWalletBalance(walletName);
    std::cout << "BALANCE INQUIRY" << "\n";
    std::cout << "Wallet [" << walletName << "]" << "\n";
    std::cout << "Current Balance: " << balance << "\n";
}

void promptDeposit(TransactionManager& manager, const std::string& walletName){
    long long amount = 0;
    std::cout << "DEPOSIT" << "\n";
    std::cout << "Wallet [" << walletName << "]" << "\n";
    std::cout << "Enter deposit amount: ";
    while (!(std::cin >> amount) || amount <= 0){
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Invalid amount. Enter deposit amount again: ";
    }  
    std::cin.ignore(10000, '\n');
    std::tuple<int, int, int> date = promptDate();
    bool ok = manager.recordIncome(date, amount, walletName, "", "");
    if (ok) std::cout << "Deposit recorded successfully." << "\n";
    else std::cout << "Failed to record deposit." << "\n";
}
