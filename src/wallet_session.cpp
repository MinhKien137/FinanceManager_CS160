#include <iostream>
#include <fstream>
#include <limits>
#include <ctime>
#include <cstdio>
#include <string>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#include <cstdio>
#endif

#include "../include/wallet_session.h"
#include "../include/deque.h"
#include "../include/data.h"
#include "../include/date.h"

#ifdef _WIN32
#include <direct.h>
#include <io.h>
#else
#include <sys/stat.h>
#endif

//Append account and wallet init records to binary files
const char* ACCOUNT_FILE_PATH = "data/account.bin";
const char* WALLET_FILE_PATH = "data/wallet.bin";
const char* TX_FILE_PATH = "data/tx.bin";
const int UI_WIDTH = 62;
bool accountsLoaded = false;
bool walletsLoaded = false;
bool txLoaded = false;
bool FIRST = false;

void ensureDataDirectoryExists(){
#ifdef _WIN32
    _mkdir("data");
#else
    mkdir("data", 0755);
#endif
}

void ClearScreen() {
#ifdef _WIN32
    // Older Windows consoles print the escape codes literally unless virtual-terminal mode is switched on.
    static bool vtEnabled = false;
    if (!vtEnabled){
        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD mode = 0;
        if (console != INVALID_HANDLE_VALUE && GetConsoleMode(console, &mode)){
            SetConsoleMode(console, mode | 0x0004);      // ENABLE_VIRTUAL_TERMINAL_PROCESSING
        }
        vtEnabled = true;
    }
#endif
    std::cout << "\033[2J\033[H\n\n";
    std::cout.flush();
}

void PauseScreen() {
    if (!std::cin) return;
    std::cout << "\nPress Enter to continue...";
    std::cout.flush();
    std::string dummy;
    std::getline(std::cin, dummy);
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

    DEQUE <Object> RemainObject;
    bool dropped = false;        // some record was removed -> the file really needs to be rewritten
    bool readFailed = false;     // the file could not be read to the end -> never rewrite it
    while (inFile.peek() != std::ifstream::traits_type::eof()){
        Object txObject;
        READ::ReadObject(txObject, inFile);
        if (!inFile){
            readFailed = true;
            break;
        }

        if (txObject.name == Trash().name){
            dropped = true;
            continue;
        }
        RemainObject.PushBack(txObject);

        if (txObject.type == 1){
            manager.recordIncome(txObject.date, txObject.money, txObject.walletId, txObject.name, txObject.description);
        }
        else if (txObject.type == 2){
            long long absMoney = (txObject.money < 0) ? -txObject.money : txObject.money;
            manager.recordExpense(txObject.date, absMoney, txObject.walletId, txObject.name, txObject.description);
        }
    }
    inFile.close();

    if (!dropped || readFailed){
        return;
    }

    const std::string tmpPath = std::string(TX_FILE_PATH) + ".tmp";
    std::ofstream outFile(tmpPath, std::ios::binary | std::ios::trunc);
    if (!outFile.is_open()){
        return;
    }
    while (!RemainObject.IsEmpty()) {
        WRITE::WriteObject(RemainObject.Front(), outFile);
        RemainObject.PopFront();
    }
    outFile.flush();
    if (!outFile){
        std::remove(tmpPath.c_str());
        return;
    }

    std::remove(TX_FILE_PATH);
    std::rename(tmpPath.c_str(), TX_FILE_PATH);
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

        if (outValue == "ALL" || outValue == "NOVALUE" || outValue == INITIAL_BALANCE_NAME) {
            std::cout << "Invalid " << label << ", please enter again.\n";
            continue;
        }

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

    ClearScreen();
    if (!FIRST) {
        printWelcomeBanner();
        FIRST = true;
    }
    printDashboard();

    while (true){
        int option;
        std::cout << "\n" << "WALLET SESSION" << "\n";
        std::cout << "1. Sign up (Create a new wallet)" << "\n";
        std::cout << "2. Log in (Use an existing wallet)" << "\n";
        std::cout << "3. Overall statistics (all wallets)" << "\n";
        std::cout << "4. Exit" << "\n";
        std::cout << "Select option (1-4): ";
        while (!(std::cin >> option) || option < 1 || option > 4){
            if (std::cin.eof() || std::cin.bad()){
                return "";
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid option. Please enter (1-4): ";
        }
        std::cin.ignore(10000, '\n');
        if (option == 3){
            promptOverallStatistics();
            ClearScreen();
            printDashboard();
            continue;
        }
        if (option == 4){
            ClearScreen();
            return "";
        }
        std::string walletName;
        if (option == 1){
            ClearScreen();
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
                if (walletName == "ALL" || walletName == "NOVALUE") {
                    std::cout << "Invalid name, please enter another name.\n";
                    continue;
                }
                if (manager.getWalletBalance(walletName) == std::numeric_limits<long long>::min() && findAccountInDeque(walletName) == nullptr){
                    break;
                }
                std::cout << "Wallet [" << walletName << "] is already taken. Try another name." << "\n\n";
            }
            if (cancelled){
                ClearScreen();
                printDashboard();
                continue;
            }
            std::string password;
            bool eof = false, invalid = false;
            while (true){
                password = readPasswordMarked("Enter password (ASCII only): ", &eof, &invalid);
                if (eof) return "";
                if (invalid){
                    std::cout << "Invalid characters detected (ASCII only, please turn off Vietnamese IME). Try again.\n\n";
                    continue;
                }
                if (!password.empty()) break;
                if (std::feof(stdin) || std::cin.eof()) return "";
                std::cout << "Password cannot be empty. Try again." << "\n\n";
            }
            long long initBalance;
            std::cout << "Enter initial balance (negative allowed for debt): ";
            while (!(std::cin >> initBalance) || initBalance > MAX_MONEY || initBalance < -MAX_MONEY){
                if (std::cin.eof() || std::cin.bad()) return "";
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Invalid balance (allowed range: +/-1,000,000,000,000,000). Please enter initial balance again: ";
            }
            std::cin.ignore(10000, '\n');
            std::string description = promptOptionalText("description");
            std::tuple<int, int, int> initDate = DATE::getCurrentDate();
            if (!manager.initWallets(walletName, initBalance, initDate)){
                std::cout << "\n" << "Failed to initialize wallet [" << walletName << "]." << "\n";
                PauseScreen();
                ClearScreen();
                printDashboard();
                continue;
            }
            if (!description.empty()){
                manager.EditWallet(walletName, walletName, description);
            }
            Object walletObject(initDate, walletName, initBalance, walletName, description, 0);
            if (!appendWalletToFile(walletObject)){
                manager.DeleteWallet(walletName);
                PauseScreen();
                ClearScreen();
                printDashboard();
                continue;
            }
            ACCOUNT newAcc(walletName, password);
            if (!appendAccountToFile(newAcc)){
                manager.DeleteWallet(walletName);
                removeWalletFromFile(walletName);
                PauseScreen();
                ClearScreen();
                printDashboard();
                continue;
            }
            accountDeque.PushBack(newAcc);
            std::cout << "\n" << "Wallet [" << walletName << "] created. Logged in successfully." << "\n"; 
            PauseScreen();
            return walletName;
        }
        ClearScreen();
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
                std::cout << "\n" << "Too many failed attempts." << "\n";
            }
        }
        if (walletName == "cancel"){
            ClearScreen();
            printDashboard();
            continue;
        }
        if (!foundWallet){
            PauseScreen();
            ClearScreen();
            printDashboard();
            continue;
        }
        ACCOUNT* acc = findAccountInDeque(walletName);
        if (acc == nullptr) {
            std::cout << "\n" << "Account data not found. Please sign in again.\n";
            PauseScreen();
            ClearScreen();
            printDashboard();
            continue;
        }
        if (acc != nullptr){
            const int maxAttempts = 5;
            int attempts = 0;
            bool check = false;
            while (attempts < maxAttempts){
                bool eof = false, invalid = false;
                std::string inputPassword = readPasswordMarked("Enter password: ", &eof, &invalid);
                if (eof) return "";
                if (invalid){
                    std::cout << "Invalid characters (ASCII only, please turn off Vietnamese IME). Try again.\n";
                    continue;
                }
                if (hasher.Hash(inputPassword) == acc -> password){
                    check = true;
                    break;
                }
                attempts++;
                if (attempts < maxAttempts){
                    std::cout << "Incorrect password (" << maxAttempts - attempts << " attempt(s) left). Please try again." << "\n";
                }
            }
            if (!check){
                std::cout << "Too many failed attempts." << "\n";
                PauseScreen();
                ClearScreen();
                printDashboard();
                continue;
            }
        }
        std::cout << "\n" << "Logged in to wallet [" << walletName << "] successfully." << "\n";
        PauseScreen();
        return walletName;
    }
}

bool promptWalletMenu(recurringTransactionManager& recurring, const std::string& walletName){
    while (true){
        ClearScreen();
        int option{};
        std::cout << "\n" << "WALLET MENU [" << walletName << "]" << "\n";
        std::cout << "1. Balance inquiry" << "\n";
        std::cout << "2. Deposit" << "\n";
        std::cout << "3. Withdraw" << "\n";
        std::cout << "4. History view" << "\n";
        std::cout << "5. Get range stats" << "\n";
        std::cout << "6. Recurring transaction management" << "\n";
        std::cout << "7. Source & category management" << "\n";
        std::cout << "8. Wallet settings (edit / delete)" << "\n";
        std::cout << "9. Back to session menu" << "\n";
        std::cout << "10. Exit" << "\n\n";
        std::cout << "Select option (1-10): ";
        while (!(std::cin >> option) || option < 1 || option > 10){
            if (std::cin.eof() || std::cin.bad()){
                return false;
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid option. Please enter 1 to 10: ";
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
            promptSourceCategoryManagement(recurring, walletName);
        }
        else if (option == 8){
            if (promptWalletSettings(recurring, walletName) == 1){
                return true;
            }
        }
        else if (option == 9){
            return true;
        }
        else{
            ClearScreen();
            return false;
        }
    }
}

void printBalanceInquiry(const std::string& walletName){
    ClearScreen();
    long long balance = manager.getWalletBalance(walletName);
    std::cout << "\n" << "BALANCE INQUIRY" << "\n";
    std::cout << "Wallet [" << walletName << "]" << "\n";
    std::cout << "Current Balance: " << balance << "\n";
    PauseScreen();
}

void promptDeposit(const std::string& walletName){
    ClearScreen();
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
    std::tuple<int, int, int> date;
    if (!promptTransactionDate(date)){
        std::cout << "\n" << "Deposit cancelled." << "\n";
        PauseScreen();
        return;
    }
    std::string sourceName;
    if (!promptRequiredText("source", sourceName)){
        std::cout << "\n" << "Deposit cancelled." << "\n";
        PauseScreen();
        return;
    }
    std::string description = promptOptionalText("description");
    bool ok = manager.recordIncome(date, amount, walletName, sourceName, description);
    if (ok){
        if (appendTransactionToFile(Object(date, sourceName, amount, walletName, description, 1))) {
            std::cout << "\n" << "Deposit recorded successfully." << "\n";
        } else {
            std::cout << "Warning: deposit recorded in session, but failed to save to disk.\n";
        }
    }
    else std::cout << "\n" << "Failed to record deposit. Wallet not found, or the amount / balance is outside the allowed range (max 1,000,000,000,000,000 per transaction)." << "\n";
    PauseScreen();
}

void promptWithdraw(const std::string& walletName){
    ClearScreen();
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

    long long currentBalance = manager.getWalletBalance(walletName);
    if (currentBalance < amount){
        std::string answer;
        std::cout << "\n" << "WARNING: this withdrawal (" << moneyStr(amount) << ") is larger than the current balance ("
                  << moneyStr(currentBalance) << ")." << "\n";
        std::cout << "The wallet balance would become " << moneyStr(currentBalance - amount) << "." << "\n";
        std::cout << "Continue? (y/N): ";
        if (!std::getline(std::cin, answer) || (answer != "y" && answer != "Y")){
            std::cout << "\n" << "Withdraw cancelled." << "\n";
            PauseScreen();
            return;
        }
    }
    
    std::tuple<int, int, int> date;
    if (!promptTransactionDate(date)){
        std::cout << "\n" << "Withdraw cancelled." << "\n";
        PauseScreen();
        return;
    }
    std::string categoryName;
    if (!promptRequiredText("category", categoryName)){
        std::cout << "\n" << "Withdraw cancelled." << "\n";
        PauseScreen();
        return;
    }
    std::string description = promptOptionalText("description");
    bool ok = manager.recordExpense(date, amount, walletName, categoryName, description);
    if (ok){
        if (appendTransactionToFile(Object(date, categoryName, -amount, walletName, description, 2))) {
            std::cout << "\n" << "Withdraw recorded successfully." << "\n";
        } else {
            std::cout << "Warning: withdraw recorded in session, but failed to save to disk.\n";
        }
    }
    else{
        std::cout << "\n" << "Failed to record withdraw. Wallet not found, or the amount / balance is outside the allowed range (max 1,000,000,000,000,000 per transaction)." << "\n";
    }
    PauseScreen();
}

bool promptTransactionDate(std::tuple<int, int, int>& outDate){
    while (true){
        std::string line;
        std::cout << "Enter date (YYYY MM DD), or press Enter for today: ";
        if (!std::getline(std::cin, line)) return false;

        for (size_t i = 0; i < line.size(); i++){
            if (line[i] == '-' || line[i] == '/' || line[i] == ',') line[i] = ' ';
        }

        std::istringstream iss(line);
        std::string first;
        if (!(iss >> first)){                       // empty line -> today
            outDate = DATE::getCurrentDate();
            return true;
        }
        if (first == "t" || first == "T" || first == "today" || first == "Today"){
            std::string extra;
            if (!(iss >> extra)){
                outDate = DATE::getCurrentDate();
                return true;
            }
        } else {
            std::istringstream parse(line);
            int y = 0, m = 0, d = 0;
            std::string extra;
            if ((parse >> y >> m >> d) && !(parse >> extra)
                && y >= 1 && y <= 16383 && m >= 1 && m <= 12 && d >= 1 && d <= DATE::NumDay(m, y)){
                outDate = std::make_tuple(y, m, d);
                return true;
            }
        }
        std::cout << "Invalid date. Use YYYY MM DD (e.g. 2026 12 10), or press Enter for today.\n\n";
    }
}

void promptHistoryView(const std::string& walletName){
    ClearScreen();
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
    std::cout << "\n";
    manager.displayHistory(walletName, startDate, endDate);
    PauseScreen();
}

void promptDateRange(std::tuple <int, int, int> &startDate, std::tuple <int, int, int> &endDate) {
    int sYear{}, sMonth{}, sDay{};
    int eYear{}, eMonth{}, eDay{};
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
}

void promptRangeStats(const std::string& walletName){
    ClearScreen();
    std::tuple<int, int, int> startDate;
    std::tuple<int, int, int> endDate;
    std::cout << "\n" << "GET RANGE STATS" << "\n";
    std::cout << "Wallet [" << walletName << "]" << "\n";
    promptDateRange(startDate, endDate);

    std::cout << "\n" << "Range: " << DATE::dateStr(startDate) << " to " << DATE::dateStr(endDate) << "\n";
    std::cout << "Total Income: " << manager.getTransactionByWallet(walletName, startDate, endDate, true) << "\n";
    std::cout << "Total Expense: " << manager.getTransactionByWallet(walletName, startDate, endDate, false) << "\n";
    std::cout << "Net Balance Change: " << manager.getNetBalanceByWallet(walletName, startDate, endDate) << "\n";
    PauseScreen();
}

void promptRecurringTransactions(recurringTransactionManager& recurring, const std::string& walletName){
    while(true){
        ClearScreen();
        int option = 0;
        std::cout << "\n" << "RECURRING TRANSACTION MANAGEMENT" << "\n";
        std::cout << "Wallet [" << walletName << "]" << "\n";
        std::cout << "1. Add recurring income" << "\n";
        std::cout << "2. Add recurring expense" << "\n";
        std::cout << "3. Delete recurring transaction" << "\n";
        std::cout << "4. Recurring statistics (by source / category)" << "\n";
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
            return;
        }
        if (option == 4){
            ClearScreen();
            int kind{};
            std::cout << "\n" << "RECURRING STATISTICS (all wallets)" << "\n";
            std::cout << "1. Recurring income by source" << "\n";
            std::cout << "2. Recurring expense by category" << "\n";
            std::cout << "Select type (1 or 2): ";
            while (!(std::cin >> kind) || (kind != 1 && kind != 2)){
                if (std::cin.eof() || std::cin.bad()){
                    return;
                }
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Invalid option. Please enter 1 or 2: ";
            }
            std::cin.ignore(10000, '\n');

            std::string statName;
            if (!promptRequiredText(kind == 1 ? "source name" : "category name", statName)){
                std::cout << "\n" << "Action cancelled." << "\n";
                PauseScreen();
                continue;
            }
            std::tuple<int, int, int> statStart;
            std::tuple<int, int, int> statEnd;
            promptDateRange(statStart, statEnd);

            long long total = (kind == 1) ? recurring.getRecurringIncomeBySource(statName, statStart, statEnd)
                                          : recurring.getRecurringExpenseByCategory(statName, statStart, statEnd);
            std::cout << "\n" << "Range: " << DATE::dateStr(statStart) << " to " << DATE::dateStr(statEnd) << "\n";
            std::cout << (kind == 1 ? "Recurring income from source [" : "Recurring expense in category [") << statName << "]: "
                      << moneyStr(total) << "\n";
            PauseScreen();
            continue;
        }
        if (option == 1 || option == 2){
            ClearScreen();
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
            PauseScreen();
        }
        else if (option == 3){
            ClearScreen();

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
                        std::cout << "\n" << "Too many failed attempts." << "\n";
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
                    std::cout << "\n" << "Too many failed attempts." << "\n";
                }
            }
            if (deleted){
                std::cout << "\n" << "Deleting recurring transaction successfully." << "\n";
            }
            PauseScreen();
        }
    }
}

bool rewriteTransactionsNameinFile(const char* path, int type, const std::string &oldName, const std::string &newName){
    std::ifstream inFile(path, std::ios::binary);
    if(!inFile.is_open()){
        return true;
    }

    DEQUE<Object> kept;
    bool changed = false;
    while(inFile.peek() != std::ifstream::traits_type::eof()){
        Object obj;
        READ::ReadObject(obj, inFile);
        if(!inFile){
            inFile.close();
            return false;
        }
        if(obj.type == type && obj.name == oldName){
            changed = true;
            obj.name = newName;
            obj.SourceKey = hasher.Hash(newName);
        }
        kept.PushBack(obj);
    }

    inFile.close();
    if(!changed){
        return true;
    }

    std::ofstream outFile(path, std::ios::binary | std::ios::trunc);
    if(!outFile.is_open()){
        return false;
    }

    DEQUE<Object>::NodePtr cur = kept.GetHead();
    while(cur !=nullptr){
        WRITE::WriteObject(cur->Val, outFile);
        cur = kept.GetNextNode(cur);
    }
    outFile.flush();
    return (bool)outFile;
}

void promptSourceCategoryManagement(recurringTransactionManager& recurring, const std::string& walletName){
    while (true){
        ClearScreen();
        int option = 0;
        std::cout << "\n" << "SOURCE & CATEGORY MANAGEMENT" << "\n";
        std::cout << "Wallet [" << walletName << "]" << "\n";
        std::cout << "1. Delete income source" << "\n";
        std::cout << "2. Delete expense category" << "\n";
        std::cout << "3. Rename income source (also updates recurring rules)" << "\n";
        std::cout << "4. Rename expense category (also updates recurring rules)" << "\n";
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
            return;
        }

        if (option == 3 || option == 4){
            ClearScreen();
            bool renameSource = (option == 3);
            std::string oldName, newName;
            std::cout << "\n" << (renameSource ? "RENAME INCOME SOURCE" : "RENAME EXPENSE CATEGORY") << "\n";
            if (!promptRequiredText(renameSource ? "current source name" : "current category name", oldName)
                || !promptRequiredText(renameSource ? "new source name" : "new category name", newName)){
                std::cout << "\n" << "Action cancelled." << "\n";
                PauseScreen();
                continue;
            }

            int rc = renameSource ? manager.EditIncomeSource(oldName, newName)
                                  : manager.EditExpenseCategory(oldName, newName);
            if (rc == 0){
                if (!rewriteTransactionsNameinFile(TX_FILE_PATH, renameSource ? 1 : 2, oldName, newName)){
                    std::cout << "\n" << "Warning: the change could not be fully saved to disk." << "\n";
                }
                int changedRules = renameSource ? recurring.renameSourceInRules(oldName, newName)
                                                : recurring.renameCategoryInRules(oldName, newName);
                std::cout << "\n" << (renameSource ? "Income source" : "Expense category") << " renamed to [" << newName << "]." << "\n";
                if (changedRules > 0){
                    std::cout << changedRules << " recurring rule(s) were updated to the new name." << "\n";
                }
            }
            else if (rc == 2){
                int changedRules = renameSource ? recurring.renameSourceInRules(oldName, newName)
                                                : recurring.renameCategoryInRules(oldName, newName);
                if (changedRules > 0){
                    std::cout << "\n" << changedRules << " recurring rule(s) were updated to [" << newName << "]." << "\n";
                }
                else{
                    std::cout << "\n" << (renameSource ? "Income source" : "Expense category") << " [" << oldName << "] not found." << "\n";
                }
            }
            else if (rc == 3){
                std::cout << "\n" << "The new name must be different from the current one." << "\n";
            }
            else if (rc == 4){
                std::cout << "\n" << "[" << newName << "] already exists. Choose another name." << "\n";
            }
            else{
                std::cout << "\n" << "This name cannot be used (reserved name)." << "\n";
            }
            PauseScreen();
            continue;
        }

        ClearScreen();
        bool isSource = (option == 1);
        std::string targetName;
        std::cout << "\n" << (isSource ? "DELETE INCOME SOURCE" : "DELETE EXPENSE CATEGORY") << "\n";
        if (!promptRequiredText(isSource ? "source name to delete" : "category name to delete", targetName)){
            std::cout << "\n" << "Action cancelled." << "\n";
            PauseScreen();
            continue;
        }

        std::string confirmation;
        std::cout << "\n" << "WARNING: deleting " << (isSource ? "income source" : "expense category") << " [" << targetName
                  << "] also DELETES ALL transactions and recurring rules that use it, in ALL wallets." << "\n";
        std::cout << "Wallet balances will change and this cannot be undone." << "\n";
        std::cout << "Type DELETE to confirm (press Enter to cancel): ";
        if (!std::getline(std::cin, confirmation) || confirmation != "DELETE"){
            std::cout << "\n" << "Action cancelled." << "\n";
            PauseScreen();
            continue;
        }

        bool ok = isSource ? manager.DeleteIncomeSource(targetName) : manager.DeleteExpenseCategory(targetName);
        if (ok){
            if (!rewriteTransactionsNameinFile(TX_FILE_PATH, isSource ? 1 : 2, targetName, Trash().name)){
                std::cout << "\n" << "Warning: the change could not be fully saved to disk." << "\n";
            }
            int removedRules = isSource ? recurring.removeRulesBySource(targetName)
                                        : recurring.removeRulesByCategory(targetName);
            std::cout << "\n" << (isSource ? "Income source" : "Expense category") << " deleted successfully." << "\n";
            if (removedRules > 0){
                std::cout << removedRules << " recurring rule(s) using it were also deleted." << "\n";
            }
        }
        else{
            int removedRules = isSource ? recurring.removeRulesBySource(targetName)
                                        : recurring.removeRulesByCategory(targetName);
            if (removedRules > 0){
                std::cout << "\n" << removedRules << " recurring rule(s) using [" << targetName << "] were deleted." << "\n";
            }
            else{
                std::cout << "\n" << (isSource ? "Income source" : "Expense category") << " not found or cannot be deleted." << "\n";
            }
        }
        PauseScreen();
    }
}

std::string moneyStr(long long v){
    bool neg = v < 0;
    std::string digits = std::to_string(neg ? -v : v);   // v is never LLONG_MIN in this app
    std::string out;
    int count = 0;
    for (int i = (int)digits.size() - 1; i >= 0; i--){
        out.insert(out.begin(), digits[i]);
        if (++count % 3 == 0 && i != 0) out.insert(out.begin(), ',');
    }
    return neg ? "-" + out : out;
}

std::string fitText(const std::string& s, size_t width){
    if (s.size() <= width) return s + std::string(width - s.size(), ' ');
    return s.substr(0, width - 3) + "...";
}

void printCentered(const std::string& text){
    int pad = UI_WIDTH - (int)text.size();
    if (pad < 0) pad = 0;
    int left = pad / 2;
    std::cout << "|" << std::string(left, ' ') << text << std::string(pad - left, ' ') << "|\n";
}

void printRow(const std::string& label, const std::string& value){
    size_t room = UI_WIDTH - 4 - value.size();           // 2 spaces on each side
    std::cout << "|  " << fitText(label, room) << value << "  |\n";
}

void printWelcomeBanner(){
    std::string bar(UI_WIDTH, '=');
    std::cout << "\n+" << bar << "+\n";
    printCentered("");
    printCentered("P E R S O N A L   F I N A N C E   M A N A G E R");
    printCentered("");
    printCentered("*  Welcome!  Track every coin, plan every goal.  *");
    printCentered("");
    std::cout << "+" << bar << "+\n";
}

void printDashboard(){
    std::string line(UI_WIDTH, '-');
    DEQUE<Object> wallets;
    walletsTree.GetAll(wallets);

    std::cout << "\n+" << line << "+\n";
    printCentered("D A S H B O A R D");
    std::cout << "+" << line << "+\n";
    printRow("TOTAL BALANCE (all wallets)", moneyStr(manager.getTotalBalanceWallets("ALL")));
    std::cout << "+" << line << "+\n";
    printRow("WALLET BALANCES", "");
    DEQUE<Object>::NodePtr node = wallets.GetHead();
    if (node == nullptr){
        printRow("   (no wallet yet - choose 1 to create your first one)", "");
    }
    while (node != nullptr){
        printRow("   - " + node->Val.name, moneyStr(manager.getTotalBalanceWallets(node->Val.name)));
        node = wallets.GetNextNode(node);
    }
    std::cout << "+" << line << "+\n";
}

void promptAllWalletsStats(){
    ClearScreen();
    std::tuple<int, int, int> startDate, endDate;
    std::cout << "\nOVERALL STATISTICS (ALL WALLETS)\n";
    promptDateRange(startDate, endDate);
    std::cout << "\nRange: " << DATE::dateStr(startDate) << " to " << DATE::dateStr(endDate) << "\n";
    std::cout << "Total Income : " << moneyStr(manager.getTotalIncome(startDate, endDate)) << "\n";
    std::cout << "Total Expense: " << moneyStr(manager.getTotalExpense(startDate, endDate)) << "\n";
    std::cout << "Net Flow     : " << moneyStr(manager.getTotalFlow(startDate, endDate)) << "\n";
    PauseScreen();
}

bool rewriteWalletRecords(const char* path, const std::string& oldName, const std::string& newName,
                          const std::string* newDescription, bool isWalletFile){
    std::ifstream inFile(path, std::ios::binary);
    if (!inFile.is_open()){
        return true;
    }
    DEQUE<Object> kept;
    bool changed = false;
    while (inFile.peek() != std::ifstream::traits_type::eof()){
        Object obj;
        READ::ReadObject(obj, inFile);
        if (!inFile){
            inFile.close();
            return false;
        }
        if (obj.walletId == oldName){
            changed = true;
            if (newName.empty()){
                continue;
            }
            obj.walletId = newName;
            if (isWalletFile){
                obj.name = newName;
                obj.WalletKey = hasher.Hash(newName);
                if (newDescription != nullptr) obj.description = *newDescription;
            }
        }
        kept.PushBack(obj);
    }
    inFile.close();
    if (!changed){
        return true;
    }
    std::ofstream outFile(path, std::ios::binary | std::ios::trunc);
    if (!outFile.is_open()){
        return false;
    }
    DEQUE<Object>::NodePtr cur = kept.GetHead();
    while (cur != nullptr){
        WRITE::WriteObject(cur->Val, outFile);
        cur = kept.GetNextNode(cur);
    }
    outFile.flush();
    return (bool)outFile;
}

bool saveAllAccounts(){
    ensureDataDirectoryExists();
    std::ofstream outFile(ACCOUNT_FILE_PATH, std::ios::binary | std::ios::trunc);
    if (!outFile.is_open()){
        return false;
    }
    DEQUE<ACCOUNT>::NodePtr cur = accountDeque.GetHead();
    while (cur != nullptr){
        WRITE::WriteAccount(cur->Val, outFile);
        cur = accountDeque.GetNextNode(cur);
    }
    outFile.flush();
    return (bool)outFile;
}

bool removeAccountByName(const std::string& name){
    DEQUE<ACCOUNT>::NodePtr cur = accountDeque.GetHead();
    while (cur != nullptr){
        if (cur->Val.name == name){
            accountDeque.deleteNode(cur);
            return saveAllAccounts();
        }
        cur = accountDeque.GetNextNode(cur);
    }
    return true;
}

int promptWalletSettings(recurringTransactionManager& recurring, const std::string& walletName){
    while (true){
        ClearScreen();
        int option{};
        std::cout << "\n" << "WALLET SETTINGS [" << walletName << "]" << "\n";
        std::cout << "1. Edit wallet (name / description)" << "\n";
        std::cout << "2. Change password" << "\n";
        std::cout << "3. Delete wallet" << "\n";
        std::cout << "4. Back to wallet menu" << "\n\n";
        std::cout << "Select option (1-4): ";
        while (!(std::cin >> option) || option < 1 || option > 4){
            if (std::cin.eof() || std::cin.bad()){
                return 0;
            }
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Invalid option. Please enter 1 to 4: ";
        }
        std::cin.ignore(10000, '\n');

        if (option == 4){
            return 0;
        }

        if (option == 1){
            ClearScreen();
            std::string newName, newDescription;
            std::cout << "\n" << "EDIT WALLET" << "\n";
            std::cout << "Enter new wallet name (press Enter to keep [" << walletName << "]): ";
            if (!std::getline(std::cin, newName)) return 0;
            std::cout << "Enter new description (press Enter to keep the current one): ";
            if (!std::getline(std::cin, newDescription)) return 0;
            if (newDescription.empty()){
                newDescription = walletsTree.get(hasher.Hash(walletName)).description;
            }
            bool renaming = (!newName.empty() && newName != walletName);
            if (renaming && (newName == "cancel" || findAccountInDeque(newName) != nullptr)){
                std::cout << "\n" << "Wallet name [" << newName << "] is not available." << "\n";
                PauseScreen();
                continue;
            }
            std::string finalName = renaming ? newName : walletName;
            int code = manager.EditWallet(walletName, finalName, newDescription);
            if (code != 0 && code != 3){
                std::cout << "\n" << "Failed to edit wallet (error code " << code << ")." << "\n";
                PauseScreen();
                continue;
            }
            bool saved = rewriteWalletRecords(WALLET_FILE_PATH, walletName, finalName, &newDescription, true);
            if (renaming){
                saved = rewriteWalletRecords(TX_FILE_PATH, walletName, finalName, nullptr, false) && saved;
                ACCOUNT* acc = findAccountInDeque(walletName);
                if (acc != nullptr){
                    acc->name = finalName;
                    saved = saveAllAccounts() && saved;
                }
                recurring.renameWalletInRules(walletName, finalName);
            }
            if (!saved){
                std::cout << "\n" << "Warning: the change could not be fully saved to disk." << "\n";
            }
            if (renaming){
                std::cout << "\n" << "Wallet renamed to [" << finalName << "]. Please log in again." << "\n";
                PauseScreen();
                return 1;
            }
            std::cout << "\n" << "Wallet description updated." << "\n";
            PauseScreen();
        }
        else if (option == 2){
            ClearScreen();
            ACCOUNT* acc = findAccountInDeque(walletName);
            if (acc == nullptr){
                std::cout << "\n" << "Account data not found." << "\n";
                PauseScreen();
                continue;
            }
            std::cout << "\n" << "CHANGE PASSWORD" << "\n";
            const int maxAttempts = 3;
            bool verified = false;
            bool cancelled = false;
            for (int attempt = 1; attempt <= maxAttempts; attempt++){
                bool eof = false;
                std::string currentPassword = readPasswordMarked("Enter current password (press Enter to cancel): ",&eof);
                if(eof) return 0;
                if (currentPassword.empty()){
                    cancelled = true;
                    break;
                }
                if (hasher.Hash(currentPassword) == acc->password){
                    verified = true;
                    break;
                }
                std::cout << "Incorrect password";
                if (attempt < maxAttempts){
                    std::cout << " (" << maxAttempts - attempt << " attempt(s) left)";
                }
                std::cout << "." << "\n";
            }
            if (cancelled){
                continue;
            }
            if (!verified){
                std::cout << "\n" << "Too many failed attempts. Password not changed." << "\n";
                PauseScreen();
                continue;
            }
            std::string newPassword;
            while (true){
                bool eof = false, invalid = false;
                std::string confirmPassword;
                newPassword = readPasswordMarked("Enter new password (ASCII only, press Enter to cancel): ", &eof, &invalid);
                if (eof) return 0;
                if (invalid){
                    std::cout << "Invalid characters detected (ASCII only, please turn off Vietnamese IME). Try again.\n\n";
                    continue;
                }
                if (newPassword.empty()){
                    cancelled = true;
                    break;
                }
                if (hasher.Hash(newPassword) == acc->password){
                    std::cout << "The new password must be different from the current one." << "\n\n";
                    continue;
                }
                confirmPassword = readPasswordMarked("Confirm new password: ", &eof, &invalid);
                if (eof) return 0;
                if (invalid || confirmPassword != newPassword){
                    std::cout << "Passwords do not match or contain invalid characters. Try again." << "\n\n";
                    continue;
                }
                break;
            }
            if (cancelled){
                continue;
            }
            tp oldPassword = acc->password;
            acc->password = hasher.Hash(newPassword);
            if (!saveAllAccounts()){
                acc->password = oldPassword;       // keep memory and file consistent
                std::cout << "\n" << "Failed to save the new password. Password not changed." << "\n";
                PauseScreen();
                continue;
            }
            std::cout << "\n" << "Password changed successfully." << "\n";
            PauseScreen();
        }
        else{
            ClearScreen();
            std::string confirm;
            std::cout << "\n" << "DELETE WALLET" << "\n";
            std::cout << "This permanently deletes wallet [" << walletName << "], all of its transactions and its recurring rules." << "\n";
            std::cout << "Type the wallet name to confirm (press Enter to cancel): ";
            if (!std::getline(std::cin, confirm)) return 0;
            if (confirm != walletName){
                if (!confirm.empty()){
                    std::cout << "\n" << "Wallet name does not match. Deletion cancelled." << "\n";
                    PauseScreen();
                }
                continue;
            }
            if (!manager.DeleteWallet(walletName)){
                std::cout << "\n" << "Failed to delete wallet [" << walletName << "]." << "\n";
                PauseScreen();
                continue;
            }
            bool saved = removeWalletFromFile(walletName);
            saved = rewriteWalletRecords(TX_FILE_PATH, walletName, "", nullptr, false) && saved;
            saved = removeAccountByName(walletName) && saved;
            recurring.removeWalletRules(walletName);
            if (!saved){
                std::cout << "\n" << "Warning: the change could not be fully saved to disk." << "\n";
            }
            std::cout << "\n" << "Wallet [" << walletName << "] deleted." << "\n";
            PauseScreen();
            return 1;
        }
    }
}

bool promptYears(ARRAY<int>& years) {
    while (true){
        years.Clear();
        std::string line;
        std::cout << "Enter one or more years separated by spaces (e.g. 2025 2026), press Enter to cancel: ";
        if (!std::getline(std::cin, line)) return false;

        std::istringstream iss(line);
        std::string token;
        bool valid = true;
        bool any = false;
        while (iss >> token){
            any = true;
            bool digitsOnly = !token.empty() && token.size() <= 4;
            for (size_t i = 0; i < token.size() && digitsOnly; i++){
                if (!(token[i] >= '0' && token[i] <= '9')) digitsOnly = false;
            }
            int year = digitsOnly ? std::stoi(token) : 0;
            if (year < 1 || year > 9999){
                std::cout << "Invalid year [" << token << "]. Years must be numbers from 1 to 9999." << "\n\n";
                valid = false;
                break;
            }
            bool duplicated = false;
            for (int i = 0; i < years.Size(); i++){
                if (years[i] == year) duplicated = true;
            }
            if (!duplicated) years.PushBack(year);
        }
        if (!any) return false;
        if (valid) return true;
    }
}

void promptOverallStatistics() {
    while (true){
        ClearScreen();
        int option{};
        std::cout << "\n" << "STATISTICS (ALL WALLETS)" << "\n";
        std::cout << "1. Statistics by date range" << "\n";
        std::cout << "2. Annual income / expense overview" << "\n";
        std::cout << "3. Annual income breakdown (by source)" << "\n";
        std::cout << "4. Annual expense breakdown (by category)" << "\n";
        std::cout << "5. Back" << "\n\n";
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
            return;
        }
        if (option == 1){
            promptAllWalletsStats();
            continue;
        }

        ClearScreen();
        ARRAY<int> years;
        if (!promptYears(years)){
            continue;
        }
        std::cout << "\n";
        if (option == 2){
            manager.DisplayAnnualOverview(years);
        }
        else if (option == 3){
            manager.DisplayAnnualIncomeBreakdown(years);
        }
        else{
            manager.DisplayAnnualExpenseBreakdown(years);
        }
        PauseScreen();
    }
}

#ifndef _WIN32
namespace {
struct TermiosGuard {
    termios oldt{};
    bool active = false;

    TermiosGuard() {
        if (isatty(STDIN_FILENO) && tcgetattr(STDIN_FILENO, &oldt) == 0) {
            termios newt = oldt;
            newt.c_lflag &= ~(ICANON | ECHO);
            newt.c_cc[VMIN] = 1;
            newt.c_cc[VTIME] = 0;
            if (tcsetattr(STDIN_FILENO, TCSANOW, &newt) == 0) {
                active = true;
            }
        }
    }

    ~TermiosGuard() {
        if (active) {
            tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        }
    }
};
}
#endif

static int readSingleCharNoEcho(){
#ifdef _WIN32
    if (!_isatty(_fileno(stdin))) {
        return std::cin.get();
    }
    return _getch();
#else
    if (!isatty(STDIN_FILENO)) {
        return std::cin.get();
    }
    return std::getchar();
#endif
}

std::string readPasswordMarked(const std::string& prompt, bool* outEof, bool* outInvalid){
    if(outEof) *outEof = false;
    if(outInvalid) *outInvalid = false;
    bool hasInvalid = false;
    std::string password = "";
    std::cout << prompt << std::flush;

#ifndef _WIN32
    TermiosGuard termGuard;
#endif

    while (true) {
        int ch = readSingleCharNoEcho();

        if (ch == EOF) {
            if(outEof) *outEof = true;
            std::cout << std::endl;
            break;
        }

        if (ch == '\r' || ch == '\n') {
            std::cout << std::endl;
            break;
        }

        if (ch == '\b' || ch == 127) {
            if (!password.empty()) {
                password.pop_back();
                std::cout << "\b \b" << std::flush;
            }
            continue;
        }

#ifdef _WIN32
        if (ch == 0 || ch == 224) {
            readSingleCharNoEcho();
            continue;
        }
#else
        if (ch == 27) {
            // Wait at most ~0.1s for the rest of an escape sequence (arrow keys send
            // ESC [ A). A lone ESC key press has nothing after it, so it must NOT
            // swallow the next character the user types.
            termios oldt{};
            bool timed = isatty(STDIN_FILENO) && tcgetattr(STDIN_FILENO, &oldt) == 0;
            if (timed) {
                termios t = oldt;
                t.c_cc[VMIN] = 0;
                t.c_cc[VTIME] = 1;
                tcsetattr(STDIN_FILENO, TCSANOW, &t);
            }
            int next = readSingleCharNoEcho();
            if (timed) {
                tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
            }
            if (next == EOF) {
                if (timed) clearerr(stdin);   // timeout: lone ESC
                else if (std::feof(stdin)) { if(outEof) *outEof = true; std::cout << std::endl; break; }
                continue;
            }
            if (next == '[' || next == 'O') {
                int c;
                do {
                    c = readSingleCharNoEcho();
                } while (c != EOF && !(c >= 0x40 && c <= 0x7E));
            } else {
                std::ungetc(next, stdin);     // not an escape sequence: handle it normally
            }
            continue;
        }
#endif

        if (ch >= 32 && ch <= 126) {
            password.push_back(static_cast<char>(ch));
            std::cout << '*' << std::flush;
        } else {
            hasInvalid = true;
        }
    }

    if (outInvalid) *outInvalid = hasInvalid;
    return password;
}