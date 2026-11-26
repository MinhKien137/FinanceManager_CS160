#include "../include/wallet_session.h"
#include "../include/deque.h"
#include "../include/data.h"
#include <iostream>
#include <fstream>
#include <limits>
#include <ctime>

//Append account to binary file
const char* ACCOUNT_FILE_PATH = "accounts.bin";
DEQUE<ACCOUNT> accountDeque;
bool accountsLoaded = false;

void ensureAccountsLoaded(){
    if (accountsLoaded){
        return;
    }
    accountsLoaded = true;
    std::ifstream inFile(ACCOUNT_FILE_PATH, std::ios::binary);
    if (!inFile.is_open()){
        return;
    }
    while (inFile.peek() != std::ifstream::traits_type::eof()){
        ACCOUNT acc;
        READ::ReadAccount(acc, inFile);
        if (!inFile){
            break;
        }
        accountDeque.PushBack(acc);
    }
}

void appendAccountToFile(const ACCOUNT& acc){
    std::ofstream outFile(ACCOUNT_FILE_PATH, std::ios::binary | std::ios::app);
    if (!outFile.is_open()){
        std::cout << "Unable to save account to file." << "\n";
        return;
    }
    WRITE::WriteAccount(acc, outFile);
}

ACCOUNT* findAccountInDeque(const std::string& name){
    ensureAccountsLoaded();
    DEQUE<ACCOUNT>::NodePtr cur = accountDeque.GetHead();
    while (cur != nullptr){
        if (cur -> Val.name == name){
            return &(cur -> Val);
        }
        cur = accountDeque.GetNextNode(cur);
    }
    return nullptr;
}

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
    if (!std::getline(std::cin, input)) return "";
    return input;
}

std::string promptWalletSession(TransactionManager& manager){
    ensureAccountsLoaded();
    while (true){
        int option;
        std::cout << "WALLET SESSION" << "\n";
        std::cout << "1. Sign up (Create a new wallet)" << "\n";
        std::cout << "2. Log in (Use an existing wallet)" << "\n";
        std::cout << "Select option (1 or 2): ";
        while (!(std::cin >> option) || (option != 1 && option != 2)){
            if (std::cin.eof() || std::cin.bad()){
                return "";
            }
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
                if (!std::getline(std::cin, walletName)) return "";
                if (walletName == "cancel"){
                    cancelled = true;
                    break;
                }
                if (walletName.empty()){
                    std::cout << "Wallet name cannot be empty. Try again." << "\n";
                    continue;
                }
                if (manager.getWalletBalance(walletName) == std::numeric_limits<long long>::min() && findAccountInDeque(walletName) == nullptr){
                    break;
                }
                std::cout << "Wallet [" << walletName << "] is already taken. Try another name" << "\n";
            }
            if (cancelled){
                std::cout << "Returning to session menu" << "\n";
                continue;
            }
            std::string password;
            while (true){
                std::cout << "Enter password: ";
                if (!std::getline(std::cin, password)) return "";
                if (!password.empty()) break;
                std::cout << "Password cannot be empty. Try again." << "\n";
            }
            long long initBalance;
            std::cout << "Enter initial balance (negative allowed for debt): ";
            while (!(std::cin >> initBalance) || initBalance <= std::numeric_limits<long long>::min()){
                if (std::cin.eof() || std::cin.bad()) return "";
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Invalid balance. Please enter initial balance again: ";
            }
            std::cin.ignore(10000, '\n');
            std::tuple<int, int, int> initDate = getCurrentDate();
            manager.initWallets(walletName, initBalance, initDate);
            ACCOUNT newAcc;
            newAcc.name = walletName;
            newAcc.password = password;
            accountDeque.PushBack(newAcc);
            appendAccountToFile(newAcc);
            std::cout << "Wallet [" << walletName << "] created. Logged in successfully." << "\n"; 
            return walletName;
        }
        std::cout << "LOG IN" << "\n";
        std::cout << "Enter wallet name (or type 'cancel' to go back): ";
        if(!std::getline(std::cin, walletName)) return "";
        if (walletName == "cancel"){
            std::cout << "Returning to session menu" << "\n";
            continue;
        }
        if (walletName.empty() || manager.getWalletBalance(walletName) == std::numeric_limits<long long>::min()){
            std::cout << "Wallet [" << walletName << "] not found. Please try again or Sign up." << "\n";
            continue;
        }
        ACCOUNT* acc = findAccountInDeque(walletName);
        if (acc != nullptr){
            const int maxAttempts = 5;
            int attempts = 0;
            bool check = false;
            while (attempts < maxAttempts){
                std::string inputPassword;
                std::cout << "Enter password: ";
                if (!std::getline(std::cin, inputPassword)){
                    return "";
                }
                if (inputPassword == acc -> password){
                    check = true;
                    break;
                }
                attempts++;
                if (attempts < maxAttempts){
                    std::cout << "Incorrect password (" << maxAttempts - attempts << " attempt(s) left). Please try again." << "\n";
                }
            }
            if (!check){
                std::cout << "Too many failed attempts. Returning to session menu." << "\n";
                continue;
            }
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
        if (std::cin.eof() || std::cin.bad()) return;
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
        if (std::cin.eof() || std::cin.bad()) return;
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