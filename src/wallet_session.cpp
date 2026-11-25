#include "../include/wallet_session.h"
#include <iostream>
#include <limits>
#include <ctime>

//Automatically update year, month, day
std::tuple<int, int, int> getCurrentDate(){
    std::time_t now = std::time(nullptr);
    std::tm* local = std::localtime(&now);
    int year = local -> tm_year + 1900;
    int month = local -> tm_mon + 1;
    int day = local -> tm_mday;
    return std::make_tuple(year, month, day);
}   

std::string promptOptionalText(const std::string& label){
    std::string input;
    std::cout << "Enter " << label << " (Optional, press Enter to skip): ";
    std::getline(std::cin, input);
    return input;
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
            std::cout << "Enter initial balance (negative allowed for debt): ";
            while (!(std::cin >> initBalance) || initBalance <= std::numeric_limits<long long>::min()){
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Invalid balance. Please enter initial balance again: ";
            }
            std::cin.ignore(10000, '\n');
            std::tuple<int, int, int> initDate = getCurrentDate();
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
    std::tuple<int, int, int> date = getCurrentDate();
    std::string sourceName = promptOptionalText("source");
    std::string description = promptOptionalText("description");
    bool ok = manager.recordIncome(date, amount, walletName, sourceName, description);
    if (ok) std::cout << "Deposit recorded successfully." << "\n";
    else std::cout << "Failed to record deposit." << "\n";
}

void promptWithdraw(TransactionManager& manager, const std::string& walletName){
    long long amount = 0;
    std::cout << "WITHDRAW" << "\n";
    std::cout << "Wallet [" << walletName << "]" << "\n";
    std::cout << "Enter withdraw amount: ";
    while (!(std::cin >> amount) || amount <= 0){
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Invalid withdraw amount. Enter withdraw amount again: ";
    }
    std::cin.ignore(10000, '\n');
    std::tuple<int, int, int> date = getCurrentDate();
    std::string categoryName = promptOptionalText("category");
    std::string description = promptOptionalText("description");
    bool ok = manager.recordExpense(date, amount, walletName, categoryName, description);
    if (ok){
        std::cout << "Withdraw recorded successfully." << "\n";
    }
    else{
        std::cout << "Failed to record withdraw. Insufficient balance or wallet not found." << "\n";
    }
}