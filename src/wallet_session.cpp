#include "../include/wallet_session.h"
#include "../include/deque.h"
#include "../include/data.h"
#include "../include/date.h"
#include <iostream>
#include <fstream>
#include <limits>
#include <ctime>

//Append account and wallet init records to binary files
const char* ACCOUNT_FILE_PATH = "data/account.bin";
const char* WALLET_FILE_PATH = "data/wallet.bin";
DEQUE<ACCOUNT> accountDeque;
bool accountsLoaded = false;
bool walletsLoaded = false;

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

void ensureWalletsLoaded(){
    if (walletsLoaded){
        return;
    }
    walletsLoaded = true;
    std::ifstream inFile(WALLET_FILE_PATH, std::ios::binary);
    if (!inFile.is_open()){
        return;
    }
    while (inFile.peek() != std::ifstream::traits_type::eof()){
        Object walletObject;
        READ::ReadObject(walletObject, inFile);
        if (!inFile){
            break;
        }
        if (manager.initWallets(walletObject.walletId, walletObject.money, walletObject.date) && !walletObject.description.empty()){
            manager.EditWallet(walletObject.walletId, walletObject.walletId, walletObject.description);
        }
    }
}

bool appendAccountToFile(const ACCOUNT& acc){
    std::ofstream outFile(ACCOUNT_FILE_PATH, std::ios::binary | std::ios::app);
    if (!outFile.is_open()){
        std::cout << "Unable to save account to file." << "\n";
        return false;
    }
    WRITE::WriteAccount(acc, outFile);
    return (bool)outFile;
}

bool appendWalletToFile(const Object& walletObject){
    std::ofstream outFile(WALLET_FILE_PATH, std::ios::binary | std::ios::app);
    if (!outFile.is_open()){
        std::cout << "Unable to save wallet to file" << "\n";
        return false;
    }
    WRITE::WriteObject(walletObject, outFile);
    return (bool)outFile;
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

std::string promptOptionalText(const std::string& label){
    std::string input;
    std::cout << "Enter " << label << " (Optional, press Enter to skip): ";
    if (!std::getline(std::cin, input)) return "";
    return input;
}

//UI function
std::string promptWalletSession(){
    ensureAccountsLoaded();
    ensureWalletsLoaded();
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
            std::string description = promptOptionalText("description");
            std::tuple<int, int, int> initDate = DATE::getCurrentDate();
            if (!manager.initWallets(walletName, initBalance, initDate)){
                std::cout << "Failed to initialize wallet [" << walletName << "]. Returning to session menu." << "\n";
                continue;
            }
            if (!description.empty()){
                manager.EditWallet(walletName, walletName, description);
            }
            Object walletObject(initDate, walletName, initBalance, walletName, description, 0);
            if (!appendWalletToFile(walletObject)){
                manager.DeleteWallet(walletName);
                std::cout << "Returning to session menu." << "\n";
                continue;
            }
            ACCOUNT newAcc;
            newAcc.name = walletName;
            newAcc.password = password;
            if (!appendAccountToFile(newAcc)){
                std::cout << "Returning to session menu." << "\n";
                continue;
            }
            accountDeque.PushBack(newAcc);
            std::cout << "Wallet [" << walletName << "] created. Logged in successfully." << "\n"; 
            return walletName;
        }
        std::cout << "LOG IN" << "\n";
        const int maxWalletAttempts = 5;
        int walletAttempts = 0;
        bool foundWallet = false;
        while (walletAttempts < maxWalletAttempts){
            std::cout << "Enter wallet name (or type 'cancel' to go back): ";
            if(!std::getline(std::cin, walletName)) return "";
            if (walletName == "cancel"){
                std::cout << "Returning to session menu" << "\n";
                break;
            }
            if (!walletName.empty() && manager.getWalletBalance(walletName) != std::numeric_limits<long long>::min()){
                foundWallet = true;
                break;
            }
            walletAttempts++;
            std::cout << "Wallet [" << walletName << "] not found.";
            if (walletAttempts < maxWalletAttempts){
                std::cout << " (" << maxWalletAttempts - walletAttempts << " attempt(s) left). Please try again or Sign up." << "\n";
            }
            else{
                std::cout << "\n" << "Too many failed attempts." <<  "\n";
            }
        }
        if (walletName == "cancel" || !foundWallet){
            std::cout << "Returning to session menu" << "\n";
            continue;
        }
        ACCOUNT* acc = findAccountInDeque(walletName);
        if (acc == nullptr) {
            std::cout << "Account data not found. Please sign up again.\n";
            continue;
        }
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

bool promptWalletMenu(recurringTransactionManager& recurring, const std::string& walletName){
    while (true){
        int option{};
        std::cout << "WALLET MENU [" << walletName << "]" << "\n";
        std::cout << "1. Balance inquiry" << "\n";
        std::cout << "2. Deposit" << "\n";
        std::cout << "3. Withdraw" << "\n";
        std::cout << "4. History view" << "\n";
        std::cout << "5. Get range stats" << "\n";
        std::cout << "6. Recurring transaction management" << "\n";
        std::cout << "7. Switch wallet" << "\n";
        std::cout << "8. EXIT" << "\n\n";
        std::cout << "Select option (1-8): ";
        while (!(std::cin >> option) || option < 1 || option > 8){
            if (std::cin.eof() || std::cin.bad()){
                return false;
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid option. Please enter 1 to 8: ";
        }
        std::cin.ignore(10000, '\n');
        if (option == 1){
            printBalanceInquiry(walletName);
        }
        else if (option == 2){
            promptDeposit(walletName);
        }
        else if (option == 3){
            promptWithdraw(walletName);
        }
        else if (option == 4){

        }
        else if (option == 5){
            promptRangeStats(walletName);
        }
        else if (option == 6){
            promptRecurringTransactions(recurring, walletName);
        }
        else if (option == 7){
            return true;
        }
        else{
            return false;
        }
    }
}

void printBalanceInquiry(const std::string& walletName){
    long long balance = manager.getWalletBalance(walletName);
    std::cout << "BALANCE INQUIRY" << "\n";
    std::cout << "Wallet [" << walletName << "]" << "\n";
    std::cout << "Current Balance: " << balance << "\n";
}

void promptDeposit(const std::string& walletName){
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
    std::tuple<int, int, int> date = DATE::getCurrentDate();
    std::string sourceName = promptOptionalText("source");
    std::string description = promptOptionalText("description");
    bool ok = manager.recordIncome(date, amount, walletName, sourceName, description);
    if (ok) std::cout << "Deposit recorded successfully." << "\n";
    else std::cout << "Failed to record deposit." << "\n";
}

void promptWithdraw(const std::string& walletName){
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
    std::tuple<int, int, int> date = DATE::getCurrentDate();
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

void promptRangeStats(const std::string& walletName){
    int sYear{}, sMonth{}, sDay{};
    int eYear{}, eMonth{}, eDay{};
    std::tuple<int, int, int> startDate;
    std::tuple<int, int, int> endDate;
    std::cout << "GET RANGE STATS" << "\n";
    std::cout << "Wallet [" << walletName << "]" << "\n";
    while (true){
        std::cout << "Enter start date (YYYY MM DD): ";
        while (!(std::cin >> sYear >> sMonth >> sDay) || sYear < 1 || sMonth < 1 || sMonth > 12 || sDay < 1 || sDay > DATE::NumDay(sMonth, sYear)){
            if (std::cin.eof() || std::cin.bad()){
                return;
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid start date. Enter start date again (YYYY MM DD): ";
        }
        std::cin.ignore(10000, '\n');
        std::cout << "Enter end date (YYYY MM DD): ";
        while (!(std::cin >> eYear >> eMonth >> eDay) || eYear < 1 || eMonth < 1 || eMonth > 12 || eDay < 1 || eDay > DATE::NumDay(eMonth, eYear)){
            if (std::cin.eof() || std::cin.bad()){
                return;
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid end date. Enter end date again (YYYY MM DD): ";
        }
        std::cin.ignore(10000, '\n');
        startDate = std::make_tuple(sYear, sMonth, sDay);
        endDate = std::make_tuple(eYear, eMonth, eDay);
        if (DATE::compareDate(startDate, endDate) <= 0){
            break;
        }
        std::cout << "Start date cannot be after end date. Please enter the range again." << "\n";
    }
    std::cout << "Range: " << sYear << "/" << sMonth << "/" << sDay << " to " << eYear << "/" << eMonth << "/" << eDay << "\n";
    std::cout << "Total Income: " << manager.getTransactionByWallet(walletName, startDate, endDate, true) << "\n";
    std::cout << "Total Expense: " << manager.getTransactionByWallet(walletName, startDate, endDate, false) << "\n";
    std::cout << "Net Balance Change: " << manager.getNetBalanceByWallet(walletName, startDate, endDate) << "\n";
}

void promptRecurringTransactions(recurringTransactionManager& recurring, const std::string& walletName){
    while(true){
        int option = 0;
        std::cout << "RECURRING TRANSACTION MANAGEMENT" << "\n";
        std::cout << "Wallet [" << walletName << "]" << "\n";
        std::cout << "1. Add recurring income" << "\n";
        std::cout << "2. Add recurring expense" << "\n";
        std::cout << "3. Check & apply recurring transactions" << "\n";
        std::cout << "4. Back to wallet menu" << "\n";
        std::cout << "Select option (1-4): ";
        while (!(std::cin >> option) || option < 1 || option > 4){
            if (std::cin.eof() || std::cin.bad()){
                return;
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid option. Please enter 1 to 4: ";
        }
        std::cin.ignore(10000, '\n');
        if (option == 4){
            return;
        }
        if (option == 1 || option == 2){
            bool isIncome = (option == 1);
            long long amount{};
            int sYear{}, sMonth{}, sDay{};
            int eYear{}, eMonth{}, eDay{};
            int hasEnd{};
            std::cout << (isIncome ? "Enter recurring income amount: " : "Enter recurring expense amount: ");
            while (!(std::cin >> amount) || amount <= 0){
                if (std::cin.eof() ||std::cin.bad()){
                    return;
                }
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Invalid amount. Enter amount again: ";
            }
            std::cin.ignore(10000, '\n');
            std::cout << "Enter start date (YYYY MM DD): ";
            while (!(std::cin >> sYear >> sMonth >> sDay) || sYear < 1 || sMonth < 1 || sMonth > 12 || sDay < 1 || sDay > DATE::NumDay(sMonth, sYear)){
                if (std::cin.eof() || std::cin.bad()){
                    return;
                }
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Invalid start date. Enter start date again (YYYY MM DD): ";
            }
            std::cin.ignore(10000, '\n');
            std::cout << "Does it have end date? (1 = Yes, 0 = No): ";
            while (!(std::cin >> hasEnd) || (hasEnd != 0 && hasEnd != 1)){
                if (std::cin.eof() || std::cin.bad()){
                    return;
                }
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Invalid option. Enter 1 (Yes) or 0 (No): ";
            }
            std::cin.ignore(10000, '\n');
            std::tuple<int, int, int> startDate = std::make_tuple(sYear, sMonth, sDay);
            std::tuple<int, int, int> endDate = std::make_tuple(0, 0, 0);
            if (hasEnd == 1){
                while(true){
                    std::cout << "Enter end date (YYYY MM DD): ";
                    while (!(std::cin >> eYear >> eMonth >> eDay) || eYear < 1 || eMonth < 1 || eMonth > 12 || eDay < 1 || eDay > DATE::NumDay(eMonth, eYear)){
                        if (std::cin.eof() || std::cin.bad()){
                            return;
                        }
                        std::cin.clear();
                        std::cin.ignore(10000, '\n');
                        std::cout << "Invalid end date. Enter end date again (YYYY MM DD): ";
                    }
                    std::cin.ignore(10000, '\n');
                    endDate = std::make_tuple(eYear, eMonth, eDay);
                    if (DATE::compareDate(startDate, endDate) <= 0){
                        break;
                    }
                    std::cout << "End date cannot be before start date. Please enter end date again." << "\n";
                }
            }
            std::string label = promptOptionalText(isIncome ? "source" : "category");
            std::string description = promptOptionalText("description");
            bool ok = isIncome ? recurring.addNewIncomeRecurring(startDate, endDate, amount, label, walletName, description)
                                : recurring.addNewExpenseRecurring(startDate, endDate, amount, label, walletName, description);
            if (ok){
                std::cout << "Recurring " << (isIncome ? "income" : "expense") << " added successfully." << "\n";
            }
            else{
                std::cout << "Failed to add recurring " << (isIncome ? "income" : "expense") << "." << "\n";
            }
        }
        else if (option == 3){
            std::tuple<int, int, int> curDate = DATE::getCurrentDate();
            bool incomeOk = recurring.checkAllIncomeTransaction(curDate);
            bool expenseOk = recurring.checkAllExpenseTransaction(curDate);
            if (incomeOk && expenseOk){
                std::cout << "Recurring transaction checked successfully." << "\n";
            }
            else{
                std::cout << "Failed while checking recurring transactions." << "\n";
            }
        }
    }
}