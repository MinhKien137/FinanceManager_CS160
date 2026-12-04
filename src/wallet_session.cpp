#include "../include/wallet_session.h"
#include "../include/deque.h"
#include "../include/data.h"
#include "../include/date.h"
#include <iostream>
#include <fstream>
#include <limits>
#include <ctime>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

//Append account and wallet init records to binary files
const char* ACCOUNT_FILE_PATH = "data/account.bin";
const char* WALLET_FILE_PATH = "data/wallet.bin";
const char* TX_FILE_PATH = "data/tx.bin";
DEQUE<ACCOUNT> accountDeque;
bool accountsLoaded = false;
bool walletsLoaded = false;
bool txLoaded = false;

void ensureDataDirectoryExists(){
#ifdef _WIN32
    _mkdir("data");
#else
    mkdir("data", 0755);
#endif
}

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

void ensureTransactionsLoaded(){
    if (txLoaded){
        return;
    }
    txLoaded = true;
    std::ifstream inFile(TX_FILE_PATH, std::ios::binary);
    if (!inFile.is_open()){
        return;
    }
    while (inFile.peek() != std::ifstream::traits_type::eof()){
        Object txObject;
        READ::ReadObject(txObject, inFile);
        if (!inFile){
            break;
        }
        if (txObject.type == 1){
            manager.recordIncome(txObject.date, txObject.money, txObject.walletId, txObject.name, txObject.description);
        }
        else if (txObject.type == 2){
            long long absMoney = (txObject.money < 0) ? -txObject.money : txObject.money;
            manager.recordExpense(txObject.date, absMoney, txObject.walletId, txObject.name, txObject.description);
        }
    }
}

bool appendTransactionToFile(const Object& txObj){
    ensureDataDirectoryExists();
    std::ofstream outFile(TX_FILE_PATH, std::ios::binary | std::ios::app);
    if (!outFile.is_open()){
        return false;
    }
    WRITE::WriteObject(txObj, outFile);
    outFile.flush();
    return (bool)outFile;
}

bool appendAccountToFile(const ACCOUNT& acc){
    ensureDataDirectoryExists();
    std::ofstream outFile(ACCOUNT_FILE_PATH, std::ios::binary | std::ios::app);
    if (!outFile.is_open()){
        std::cout << "\n" << "Unable to save account to file." << "\n";
        return false;
    }
    WRITE::WriteAccount(acc, outFile);
    return (bool)outFile;
}

bool appendWalletToFile(const Object& walletObject){
    ensureDataDirectoryExists();
    std::ofstream outFile(WALLET_FILE_PATH, std::ios::binary | std::ios::app);
    if (!outFile.is_open()){
        std::cout << "\n" << "Unable to save wallet to file." << "\n";
        return false;
    }
    WRITE::WriteObject(walletObject, outFile);
    return (bool)outFile;
}

bool removeWalletFromFile(const std::string& targetWalletName){
    std::ifstream inFile(WALLET_FILE_PATH, std::ios::binary);
    if (!inFile.is_open()){
        return false;
    }
    DEQUE<Object> keptWallets;
    int removedCount{};
    while (inFile.peek() != std::ifstream::traits_type::eof()){
        Object walletObject;
        READ::ReadObject(walletObject, inFile);
        if (!inFile){
            inFile.close();
            return false;
        }
        if (walletObject.walletId != targetWalletName){
            keptWallets.PushBack(walletObject);
        }
        else{
            removedCount++;
        }
    }
    inFile.close();
    if (removedCount == 0){
        return true;
    }
    std::ofstream outFile(WALLET_FILE_PATH, std::ios::binary | std::ios::trunc);
    if (!outFile.is_open()){
        return false;
    }
    DEQUE<Object>::NodePtr cur = keptWallets.GetHead();
    while (cur != nullptr){
        WRITE::WriteObject(cur -> Val, outFile);
        if (!outFile){
            outFile.close();
            return false;
        }
        cur = keptWallets.GetNextNode(cur);
    }
    outFile.flush();
    bool ok = (bool)outFile;
    outFile.close();
    return ok;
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

bool promptRequiredText(const std::string& label, std::string& outValue){
    while (true){
        std::cout << "Enter " << label << ": ";
        if (!std::getline(std::cin, outValue)) return false;
        if (!outValue.empty()){
            return true;
        }
        std::cout << label << " cannot be empty. Try again." << "\n\n";
    }
}

//UI function
std::string promptWalletSession(){
    ensureAccountsLoaded();
    ensureWalletsLoaded();
    ensureTransactionsLoaded();
    while (true){
        int option;
        std::cout << "\n" << "WALLET SESSION" << "\n";
        std::cout << "1. Sign up (Create a new wallet)" << "\n";
        std::cout << "2. Log in (Use an existing wallet)" << "\n";
        std::cout << "3. Exit" << "\n";
        std::cout << "Select option (1-3): ";
        while (!(std::cin >> option) || option < 1 || option > 3){
            if (std::cin.eof() || std::cin.bad()){
                return "";
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid option. Please enter (1-3): ";
        }
        std::cin.ignore(10000, '\n');
        if (option == 3){
            return"";
        }
        std::string walletName;
        if (option == 1){
            std::cout << "\n" << "SIGN UP (NEW WALLET)" << "\n";
            bool cancelled = false;
            while (true){
                std::cout << "Enter new wallet name (or type 'cancel' to go back): ";
                if (!std::getline(std::cin, walletName)) return "";
                if (walletName == "cancel"){
                    cancelled = true;
                    break;
                }
                if (walletName.empty()){
                    std::cout << "Wallet name cannot be empty. Try again." << "\n\n";
                    continue;
                }
                if (manager.getWalletBalance(walletName) == std::numeric_limits<long long>::min() && findAccountInDeque(walletName) == nullptr){
                    break;
                }
                std::cout << "Wallet [" << walletName << "] is already taken. Try another name." << "\n\n";
            }
            if (cancelled){
                std::cout << "\n" << "Returning to session menu." << "\n";
                continue;
            }
            std::string password;
            while (true){
                std::cout << "Enter password: ";
                if (!std::getline(std::cin, password)) return "";
                if (!password.empty()) break;
                std::cout << "Password cannot be empty. Try again." << "\n\n";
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
                std::cout << "\n" << "Failed to initialize wallet [" << walletName << "]. Returning to session menu." << "\n";
                continue;
            }
            if (!description.empty()){
                manager.EditWallet(walletName, walletName, description);
            }
            Object walletObject(initDate, walletName, initBalance, walletName, description, 0);
            if (!appendWalletToFile(walletObject)){
                manager.DeleteWallet(walletName);
                std::cout << "\n" << "Returning to session menu." << "\n";
                continue;
            }
            ACCOUNT newAcc;
            newAcc.name = walletName;
            newAcc.password = password;
            if (!appendAccountToFile(newAcc)){
                manager.DeleteWallet(walletName);
                removeWalletFromFile(walletName);
                std::cout << "\n" << "Returning to session menu." << "\n";
                continue;
            }
            accountDeque.PushBack(newAcc);
            std::cout << "\n" << "Wallet [" << walletName << "] created. Logged in successfully." << "\n"; 
            return walletName;
        }
        std::cout << "\n" << "LOG IN" << "\n";
        const int maxWalletAttempts = 5;
        int walletAttempts = 0;
        bool foundWallet = false;
        while (walletAttempts < maxWalletAttempts){
            std::cout << "Enter wallet name (or type 'cancel' to go back): ";
            if(!std::getline(std::cin, walletName)) return "";
            if (walletName == "cancel"){
                break;
            }
            if (!walletName.empty() && manager.getWalletBalance(walletName) != std::numeric_limits<long long>::min()){
                foundWallet = true;
                break;
            }
            walletAttempts++;
            std::cout << "Wallet [" << walletName << "] not found.";
            if (walletAttempts < maxWalletAttempts){
                std::cout << " (" << maxWalletAttempts - walletAttempts << " attempt(s) left). Please try again or Sign up." << "\n\n";
            }
            else{
                std::cout << "\n" << "Too many failed attempts." <<  "\n";
            }
        }
        if (walletName == "cancel" || !foundWallet){
            std::cout << "\n" << "Returning to session menu." << "\n";
            continue;
        }
        ACCOUNT* acc = findAccountInDeque(walletName);
        if (acc == nullptr) {
            std::cout << "\n" << "Account data not found. Please sign up again.\n";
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
        std::cout << "\n" << "Logged in to wallet [" << walletName << "] successfully." << "\n";
        return walletName;
    }
}

bool promptWalletMenu(recurringTransactionManager& recurring, const std::string& walletName){
    while (true){
        int option{};
        std::cout << "\n" << "WALLET MENU [" << walletName << "]" << "\n";
        std::cout << "1. Balance inquiry" << "\n";
        std::cout << "2. Deposit" << "\n";
        std::cout << "3. Withdraw" << "\n";
        std::cout << "4. History view" << "\n";
        std::cout << "5. Get range stats" << "\n";
        std::cout << "6. Recurring transaction management" << "\n";
        std::cout << "7. Source & category management" << "\n";
        std::cout << "8. Switch wallet" << "\n";
        std::cout << "9. EXIT" << "\n\n";
        std::cout << "Select option (1-9): ";
        while (!(std::cin >> option) || option < 1 || option > 9){
            if (std::cin.eof() || std::cin.bad()){
                return false;
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid option. Please enter 1 to 9: ";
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
            promptHistoryView(walletName);
        }
        else if (option == 5){
            promptRangeStats(walletName);
        }
        else if (option == 6){
            promptRecurringTransactions(recurring, walletName);
        }
        else if (option == 7){
            promptSourceCategoryManagement(walletName);
        }
        else if (option == 8){
            std::cout << "\n" << "Returning to wallet session." << "\n";
            return true;
        }
        else{
            return false;
        }
    }
}

void printBalanceInquiry(const std::string& walletName){
    long long balance = manager.getWalletBalance(walletName);
    std::cout << "\n" << "BALANCE INQUIRY" << "\n";
    std::cout << "Wallet [" << walletName << "]" << "\n";
    std::cout << "Current Balance: " << balance << "\n";
}

void promptDeposit(const std::string& walletName){
    long long amount = 0;
    std::cout << "\n" << "DEPOSIT" << "\n";
    std::cout << "Wallet [" << walletName << "]" << "\n";
    std::cout << "Enter deposit amount: ";
    while (!(std::cin >> amount) || amount <= 0){
        if (std::cin.eof() || std::cin.bad()) return;
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "\n" << "Invalid amount. Enter deposit amount again: ";
    }
    std::cin.ignore(10000, '\n');
    std::tuple<int, int, int> date = DATE::getCurrentDate();
    std::string sourceName;
    if (!promptRequiredText("source", sourceName)){
        std::cout << "\n" << "Deposit cancelled. Returning to wallet menu." << "\n";
        return;
    }
    std::string description = promptOptionalText("description");
    bool ok = manager.recordIncome(date, amount, walletName, sourceName, description);
    if (ok){
        appendTransactionToFile(Object(date, sourceName, amount, walletName, description, 1));
        std::cout << "\n" << "Deposit recorded successfully." << "\n";
    }
    else std::cout << "\n" << "Failed to record deposit." << "\n";
}

void promptWithdraw(const std::string& walletName){
    long long amount = 0;
    std::cout << "\n" << "WITHDRAW" << "\n";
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
    std::string categoryName;
    if (!promptRequiredText("category", categoryName)){
        std::cout << "\n" << "Withdraw cancelled. Returning to wallet menu." << "\n";
        return;
    }
    std::string description = promptOptionalText("description");
    bool ok = manager.recordExpense(date, amount, walletName, categoryName, description);
    if (ok){
        appendTransactionToFile(Object(date, categoryName, -amount, walletName, description, 2));
        std::cout << "\n" << "Withdraw recorded successfully." << "\n";
    }
    else{
        std::cout << "\n" << "Failed to record withdraw. Insufficient balance or wallet not found." << "\n";
    }
}

void promptHistoryView(const std::string& walletName){
    int sYear{}, sMonth{}, sDay{};
    int eYear{}, eMonth{}, eDay{};
    std::tuple<int, int, int> startDate;
    std::tuple<int, int, int> endDate;
    std::cout << "\n" << "HISTORY VIEW" << "\n";
    std::cout << "Wallet [" << walletName << "]" << "\n";
    while (true){
        std::cout << "Enter start date (YYYY MM DD): ";
        while (!(std::cin >> sYear >> sMonth >> sDay) || sYear < 1 || sYear > 16383 || sMonth < 1 || sMonth > 12 || sDay < 1 || sDay > DATE::NumDay(sMonth, sYear)){
            if (std::cin.eof() || std::cin.bad()){
                return;
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid start date. Enter start date again (YYYY MM DD): ";
        }
        std::cin.ignore(10000, '\n');
        std::cout << "Enter end date (YYYY MM DD): ";
        while (!(std::cin >> eYear >> eMonth >> eDay) || eYear < 1 || eYear > 16383 || eMonth < 1 || eMonth > 12 || eDay < 1 || eDay > DATE::NumDay(eMonth, eYear)){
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
        std::cout << "Start date cannot be after end date. Please enter the range again." << "\n\n";
    }
    manager.displayHistory(startDate, endDate);
}

void promptRangeStats(const std::string& walletName){
    int sYear{}, sMonth{}, sDay{};
    int eYear{}, eMonth{}, eDay{};
    std::tuple<int, int, int> startDate;
    std::tuple<int, int, int> endDate;
    std::cout << "\n" << "GET RANGE STATS" << "\n";
    std::cout << "Wallet [" << walletName << "]" << "\n";
    while (true){
        std::cout << "Enter start date (YYYY MM DD): ";
        while (!(std::cin >> sYear >> sMonth >> sDay) || sYear < 1 || sYear > 16383 || sMonth < 1 || sMonth > 12 || sDay < 1 || sDay > DATE::NumDay(sMonth, sYear)){
            if (std::cin.eof() || std::cin.bad()){
                return;
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid start date. Enter start date again (YYYY MM DD): ";
        }
        std::cin.ignore(10000, '\n');
        std::cout << "Enter end date (YYYY MM DD): ";
        while (!(std::cin >> eYear >> eMonth >> eDay) || eYear < 1 || eYear > 16383 || eMonth < 1 || eMonth > 12 || eDay < 1 || eDay > DATE::NumDay(eMonth, eYear)){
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
        std::cout << "Start date cannot be after end date. Please enter the range again." << "\n\n";
    }
    std::cout << "\n" << "Range: " << sYear << "/" << sMonth << "/" << sDay << " to " << eYear << "/" << eMonth << "/" << eDay << "\n";
    std::cout << "Total Income: " << manager.getTransactionByWallet(walletName, startDate, endDate, true) << "\n";
    std::cout << "Total Expense: " << manager.getTransactionByWallet(walletName, startDate, endDate, false) << "\n";
    std::cout << "Net Balance Change: " << manager.getNetBalanceByWallet(walletName, startDate, endDate) << "\n\n";
}

void promptRecurringTransactions(recurringTransactionManager& recurring, const std::string& walletName){
    while(true){
        int option = 0;
        std::cout << "\n" << "RECURRING TRANSACTION MANAGEMENT" << "\n";
        std::cout << "Wallet [" << walletName << "]" << "\n";
        std::cout << "1. Add recurring income" << "\n";
        std::cout << "2. Add recurring expense" << "\n";
        std::cout << "3. Check & apply recurring transactions" << "\n";
        std::cout << "4. Delete recurring transaction" << "\n";
        std::cout << "5. Back to wallet menu" << "\n";
        std::cout << "Select option (1-5): ";
        while (!(std::cin >> option) || option < 1 || option > 5){
            if (std::cin.eof() || std::cin.bad()){
                return;
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid option. Please enter 1 to 5: ";
        }
        std::cin.ignore(10000, '\n');
        if (option == 5){
            std::cout << "\n" << "Returning to wallet menu." << "\n";
            return;
        }
        if (option == 1 || option == 2){
            bool isIncome = (option == 1);
            long long amount{};
            int sYear{}, sMonth{}, sDay{};
            int eYear{}, eMonth{}, eDay{};
            int hasEnd{};
            std::cout << (isIncome ? "\nADD RECURRING INCOME\n" : "\nADD RECURRING EXPENSE\n");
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
            while (!(std::cin >> sYear >> sMonth >> sDay) || sYear < 1 || sYear > 16383 || sMonth < 1 || sMonth > 12 || sDay < 1 || sDay > DATE::NumDay(sMonth, sYear)){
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
                    while (!(std::cin >> eYear >> eMonth >> eDay) || eYear < 1 || eYear > 16383 || eMonth < 1 || eMonth > 12 || eDay < 1 || eDay > DATE::NumDay(eMonth, eYear)){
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
                    std::cout << "End date cannot be before start date. Please enter end date again." << "\n\n";
                }
            }
            std::string label = promptOptionalText(isIncome ? "source" : "category");
            std::string description = promptOptionalText("description");
            bool ok = isIncome ? recurring.addNewIncomeRecurring(startDate, endDate, amount, label, walletName, description)
                                : recurring.addNewExpenseRecurring(startDate, endDate, amount, label, walletName, description);
            if (ok){
                std::cout << "\n" << "Recurring " << (isIncome ? "income" : "expense") << " added successfully." << "\n";
            }
            else{
                std::cout << "\n" << "Failed to add recurring " << (isIncome ? "income" : "expense") << "." << "\n";
            }
        }
        else if (option == 3){
            std::tuple<int, int, int> curDate = DATE::getCurrentDate();
            bool incomeOk = recurring.checkAllIncomeTransaction(curDate);
            bool expenseOk = recurring.checkAllExpenseTransaction(curDate);
            if (incomeOk && expenseOk){
                std::cout << "\n" << "Recurring transaction checked successfully." << "\n";
            }
            else{
                std::cout << "\n" << "Failed while checking recurring transactions." << "\n";
            }
        }
        else if (option == 4){
            int choice{};
            std::cout << "\n" << "DELETE RECURRING TRANSACTION" << "\n";
            std::cout << "1. Delete recurring income by source" << "\n";
            std::cout << "2. Delete recurring expense by category" << "\n";
            std::cout << "Select type (1 or 2): ";
            while (!(std::cin >> choice) || (choice != 1 && choice != 2)){
                if (std::cin.eof() || std::cin.bad()){
                    return;
                }
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Invalid option. Please enter 1 or 2: ";
            }
            std::cin.ignore(10000, '\n');
            const int maxNameAttempts = 5;
            int nameAttempts = 0;
            std::string targetName;
            bool deleted = false;
            while (nameAttempts < maxNameAttempts){
                std::cout << (choice == 1 ? "Enter source name to delete: " : "Enter category name to delete: ");
                if (!std::getline(std::cin, targetName)){
                    return;
                }
                if (targetName.empty()){
                    nameAttempts++;
                    std::cout << "Name cannot be empty.";
                    if (nameAttempts < maxNameAttempts){
                        std::cout << " (" << maxNameAttempts - nameAttempts << " attempt(s) left). Try again." << "\n\n";
                    }
                    else{
                        std::cout << "\n" << "Too many failed attempts. Returning to recurring menu." << "\n";
                    }
                    continue;
                }
                deleted = (choice == 1) ? recurring.deleteRecurringIncomeByUser(walletName, targetName) : recurring.deleteRecurringExpenseByUser(walletName, targetName);
                if (deleted){
                    break;
                }
                nameAttempts++; 
                std::cout << "Recurring transaction not found for wallet [" << walletName << "].";
                if (nameAttempts < maxNameAttempts){
                    std::cout << " (" << maxNameAttempts - nameAttempts << " attempt(s) left). Try again." << "\n\n";
                }
                else{
                    std::cout << "\n" << "Too many failed attempts. Returning to recurring menu." << "\n";
                }
            }
            if (deleted){
                std::cout << "\n" << "Deleting recurring transaction successfully." << "\n";
            }
        }
    }
}

void promptSourceCategoryManagement(const std::string& walletName){
    while (true){
        int option = 0;
        std::cout << "\n" << "SOURCE & CATEGORY MANAGEMENT" << "\n";
        std::cout << "Wallet [" << walletName << "]" << "\n";
        std::cout << "1. Delete income source" << "\n";
        std::cout << "2. Delete expense category" << "\n";
        std::cout << "3. Back to wallet menu" << "\n";
        std::cout << "Select option (1-3): ";
        while (!(std::cin >> option) || option < 1 || option > 3){
            if (std::cin.eof() || std::cin.bad()){
                return;
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid option. Please enter 1 to 3: ";
        }
        std::cin.ignore(10000, '\n');

        if (option == 3){
            std::cout << "\n" << "Returning to wallet menu." << "\n";
            return;
        }

        bool isSource = (option == 1);
        std::string targetName;
        std::cout << "\n" << (isSource ? "DELETE INCOME SOURCE" : "DELETE EXPENSE CATEGORY") << "\n";
        if (!promptRequiredText(isSource ? "source name to delete" : "category name to delete", targetName)){
            std::cout << "\n" << "Action cancelled. Returning to source & category menu." << "\n";
            continue;
        }

        bool ok = isSource ? manager.DeleteIncomeSource(targetName) : manager.DeleteExpenseCategory(targetName);
        if (ok){
            std::cout << "\n" << (isSource ? "Income source" : "Expense category") << " deleted successfully." << "\n";
        }
        else{
            std::cout << "\n" << (isSource ? "Income source" : "Expense category") << " not found or cannot be deleted." << "\n";
        }
    }
}