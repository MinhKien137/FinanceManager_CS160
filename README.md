# Personal Finance Manager (FinanceManager_CS160)

A console-based **Personal Finance Manager** written in **C++17** for the _Introduction to Programming_ final project (Department of Software Engineering, FIT – VNU-HCMUS). The application lets users record daily income and expenses, automate monthly recurring transactions, manage shared master data (wallets, income sources, expense categories), and view aggregated statistics. All data is persisted to disk between sessions.

> **Project status:** work in progress. The backend is largely complete (custom BSTs, a generic deque, hashing, date utilities, the transaction manager, the recurring-transaction manager and a binary serialization module). The console wallet session is implemented end to end: sign up (with password) / log in, wallet menu, balance inquiry, deposit, withdraw, history view, per-wallet range statistics, the recurring-transaction menu (add / delete) and a menu to delete income sources and expense categories. `main.cpp` now runs the application loop (log in / sign up, apply due recurring transactions, wallet menu, switch wallet / exit). Accounts, wallets, transactions and recurring rules are saved to and loaded from binary files. Still to be done: the Dashboard, annual reports, the remaining master-data menus (add / edit), and persistence of master-data changes.

---

## Table of Contents

- [Team & Work Division](#team--work-division)
- [Features](#features)
- [Technical Constraints](#technical-constraints)
- [Project Structure](#project-structure)
- [Core Components](#core-components)
- [Requirements](#requirements)
- [Build & Run](#build--run)
- [Usage](#usage)
- [AI Usage Declaration](#ai-usage-declaration)
- [Contributing / Git Workflow](#contributing--git-workflow)

---

## Team & Work Division

|Member|Student ID|GitHub|Responsibilities|
|---|---|---|---|
|Nguyen Ngoc Minh Kien|26125043|[@MinhKien137](https://github.com/MinhKien137)|Main developer of `bst` (`BST_KEY`, `BST_DATE`) and `data` (binary serialization). Wrote the initial versions of `date` and `object`. Generalized `DEQUE` into a template so it can store any element type. Reviewed all modules and fixed bugs in the remaining files.|
|Huynh Phat Tai|26125067|[@TaiVN2k8](https://github.com/TaiVN2k8)|Implemented `deque` (the original doubly linked list) and `TransactionManager` (wallets, income sources, expense categories, transactions, range queries). Extended `object` with the features the managers need.|
|Phan Hoang Huy Thinh|26125077|[@HuyThinh2009](https://github.com/HuyThinh2009)|Implemented `hash` and `recurringTransactionManager` (monthly rules, due-transaction checks, no duplicates). Extended `date` with the required features (month arithmetic, date comparison). Added persistence for recurring rules (`data/recurring.bin`) and automatic application of due recurring transactions.|
|Pham Nguyen Gia Bao|26125008|[@eugen-4808](https://github.com/eugen-4808)|Implemented `wallet_session`: the console I/O layer (sign up / log in, wallet menu, balance inquiry, deposit, withdraw, history view, range statistics, recurring-transaction menu, source & category menu) with input validation, and the binary files for accounts, wallets and transactions.|

**Collaboration tools:** GitHub (version control, mandatory).

## Features

### 1. Transaction Management

Record and manage daily income and expense transactions. The system stores **IDs** internally for logic processing, but always shows the corresponding **names** in the UI.

|Transaction|Fields|
|---|---|
|**Income**|Date · Income Source (stored as Source ID, shown as Source Name) · Amount · Wallet (stored as Wallet ID, shown as Wallet Name) · Description|
|**Expense**|Date · Expense Category (stored as Category ID, shown as Category Name) · Amount · Wallet (stored as Wallet ID, shown as Wallet Name) · Description|

### 2. Recurring Transactions

- Pre-create recurring income or expense transactions on a **monthly** basis.
- **Start date** is required; **end date** is optional (leave blank for indefinite recurrence).
- The system checks every recurring rule and adds the transaction for the **current month** if the conditions are met. A transaction is never added twice for the same cycle. Day-of-month drift is avoided (a rule created on the 31st is clamped to the last day of shorter months).

### 3. Master Data Management

Add, edit, and delete the shared lists used during data entry, so input stays consistent:

- **Expense Categories** – e.g. Food, Rent, Transportation (Category Code/ID + Category Name)
- **Income Sources** – e.g. Salary, Bonus, Savings Interest (Source Code/ID + Source Name)
- **Wallets** – e.g. Cash, Bank Account, Credit Card (Wallet Code/ID + Wallet Name)

The add / edit / delete operations are implemented in `TransactionManager`. In the console, only deleting income sources and expense categories is available (_Source & category management_ in the wallet menu); the other menus are still to be done.

### 4. Statistics & Reporting

|Report|Description|
|---|---|
|**Time-based statistics**|Total income, total expense, and net balance (income − expense) between two dates chosen by the user.|
|**Time & wallet-based statistics**|Total income/expense in a time range, broken down per wallet (e.g. how much the "Cash" wallet spent this month). Available in the wallet menu as _Get range stats_.|
|**Annual income/expense overview**|For one or more selected years: total income, total expense, and net balance.|
|**Annual income breakdown**|For one or more selected years: total income and the amount aggregated by each income source.|
|**Annual expense breakdown**|For one or more selected years: total expense and the amount aggregated by each expense category.|

### 5. Data Persistence

- All application data is serialized to a file in **binary** format using `<fstream>` (`data` module).
- Saved data is **loaded automatically** on startup, so nothing is lost when the application is closed and reopened.
- Currently implemented for **accounts** (`data/account.bin`), **wallets** (`data/wallet.bin`), **transactions** (`data/tx.bin`) and **recurring rules** (`data/recurring.bin`). Income sources and expense categories are rebuilt from the saved transactions; changes made to them (e.g. deleting a source or category) are not yet persisted.

### User Interface (Console / CLI)

- **Dashboard (main screen):** shown on launch, with the **total balance** across all wallets, the **balance of each wallet**, and a **navigation menu** (e.g. Add Transaction, Statistics, Settings).
- **Navigation flow:** after completing any function (e.g. saving a transaction or finishing a configuration), the app automatically returns to the Dashboard.

### Wallet Session (Sign up / Log in)

Users work inside a **wallet session**:

- **Sign up** creates a new wallet (unique name, password, initial balance, start date).
- **Log in** opens an existing wallet by name, with a limited number of attempts. The chosen wallet stays active for the whole session, and its name is hashed into a key used for all lookups.
- Inputs are guarded: numeric input is validated and the input buffer is cleared on bad text, dates are validated against real month lengths (including leap years), and amounts must be positive.
- **Wallet menu:** Balance inquiry · Deposit · Withdraw · History view · Get range stats · Recurring transaction management · Source & category management · Switch wallet · Exit.
- **Recurring menu:** Add recurring income · Add recurring expense · Delete recurring transaction · Back. Due recurring transactions are applied automatically after logging in.
- **Source & category menu:** Delete income source · Delete expense category · Back.
- The menu flow and input guards are described in [`ATM_Function.md`](ATM_Function.md).

## Technical Constraints

This project follows the course requirements:

- **Language:** C++ for all application logic.
- **Object modeling:** `struct` / `class` for key entities (Transaction, Category, Income Source, Wallet).
- **Custom dynamic arrays:** lists of objects are stored in manually managed dynamic structures (`new` / `delete`).
- **No STL containers:** `std::vector`, `std::list`, `std::map`, etc. are **not** allowed. `std::string` is permitted for text.
- **File I/O:** `<fstream>` for binary or XML storage.
- **UI:** console-based interface using standard input/output.

## Project Structure

```
FinanceManager_CS160/
├── Makefile                  # Cross-platform build (Windows / macOS / Linux)
├── README.md
├── ATM_Function.md           # Design notes: wallet session menu flow and input guards
├── .gitignore
├── docs/
│   └── AI_Declaration.md     # Log of all AI tool usage
├── include/                  # Header files
│   ├── bst.h
│   ├── data.h
│   ├── date.h
│   ├── deque.h
│   ├── hash.h
│   ├── object.h
│   ├── recurringTransactionManager.h
│   ├── TransactionManager.h
│   └── wallet_session.h
└── src/                      # Implementations
    ├── bst.cpp
    ├── data.cpp
    ├── date.cpp
    ├── deque.tpp             # Template implementation, included by deque.h
    ├── hash.cpp
    ├── main.cpp              # Entry point (application loop: session, recurring check, wallet menu)
    ├── object.cpp
    ├── recurringTransactionManager.cpp
    ├── TransactionManager.cpp
    └── wallet_session.cpp
```

At runtime the application also creates binary files under `data/` (`account.bin`, `wallet.bin`, `tx.bin`, `recurring.bin`).

## Core Components

Dates are represented as `std::tuple<int, int, int>` in the form `<year, month, day>`, so lexicographic comparison matches chronological order. Wallets, income sources, and expense categories are identified by the hash of their name.

The modules are layered as follows:

```
                wallet_session (console I/O) ──────► DATA (binary files)
                  │                    │
   one-time       │                    │   recurring
   transactions   │                    ▼   transactions
                  │        recurringTransactionManager ───────┐
                  │                    │                      │ its own trees
                  ▼                    │ records each due     ▼ and history
           TransactionManager ◄────────┘ monthly transaction  BST_KEY · BST_DATE · DEQUE
                  │
      ┌───────────┼───────────┐
      ▼           ▼           ▼
   BST_KEY     BST_DATE      DEQUE
      │
      ▼
 BST_DATE (one per key)
 
          Object · HASH · DATE
```

`wallet_session` talks to `TransactionManager` directly for one-time (non-recurring) transactions, and goes through `recurringTransactionManager` for recurring ones. `recurringTransactionManager` itself relies on `TransactionManager` to record every transaction it generates, and also keeps its own `BST_KEY` / `BST_DATE` trees and `DEQUE` lists for recurring income, expenses, and history. `wallet_session` uses the `DATA` module to save and load accounts, wallets and transactions, and `recurringTransactionManager` uses it to save and load recurring rules.

|Module|Files|Description|
|---|---|---|
|**Object**|`object.h/.cpp`|Basic record for wallets and transactions (`date`, `key`, `name`, `money`, `walletId`, `description`, `type`). `type` is `0` for wallet, `1` for income and `2` for expense. `Trash()` returns a sentinel object (`"NOVALUE"`, minimum `long long`) for failed lookups; `IsIncome()` / `IsExpense()` are type helpers.|
|**Hash**|`hash.h/.cpp`|`hasher.Hash(name)` returns a triple of three independent string hashes, used as a unique key for each named entity.|
|**BST_KEY**|`bst.h/.cpp`|BST ordered by key. Records with the same key are merged into one node holding the total balance and the date of the latest update. Supports `get`, `GetRange`, `DeleteNode`, and `DeleteAll`. Each node owns a `BST_DATE`.|
|**BST_DATE**|`bst.h/.cpp`|Tree over encoded dates (year / month / day packed into a fixed 23-bit code) that keeps cumulative income and expense sums, so `GetRange(date1, date2, type)` returns the total money in a time interval in constant depth, regardless of insertion order. Supports the time-based and annual statistics.|
|**DEQUE**|`deque.h`, `deque.tpp`|Generic doubly linked list (`DEQUE<T>`) with `PushFront`, `PushBack`, `PopFront`, `PopBack`, `Front`, `Back`, `deleteNode`, `GetHead`, `GetNextNode`, `Size`, `IsEmpty`. Copying is disabled to prevent double-free errors.|
|**TransactionManager**|`TransactionManager.h/.cpp`|Central manager for wallets, income sources, and expense categories. `initWallets`, `recordIncome` / `recordExpense` (validating wallet existence, amount, and sufficient balance for expenses), transaction history, add / edit / delete for wallets, income sources and expense categories, and range queries: `getIncomeBySource`, `getExpenseByCategory`, `getTransactionByWallet`, `getNetBalanceByWallet`, `getTotalIncome`, `getTotalExpense`, `getTotalFlow`, `getWalletBalance`. `displayHistory()` prints a wallet's transactions in a date range as a table with a summary line.|
|**recurringTransactionManager**|`recurringTransactionManager.h/.cpp`|Manages monthly recurring income/expense rules (`RecurringRecord`: start date, optional end date, last applied date, original day, number of months done). `checkAll...Transaction` applies every due month through `TransactionManager`, never duplicates a cycle, and removes rules past their end date. Users can delete a rule early with `deleteRecurring...ByUser`. Rules are saved to / loaded from `data/recurring.bin` (`saveRecurringRules` / `loadRecurringRules`). Also provides range queries over recurring transactions.|
|**wallet_session**|`wallet_session.h/.cpp`|Console interaction: `promptWalletSession` (sign up / log in), `promptWalletMenu`, `printBalanceInquiry`, `promptDeposit`, `promptWithdraw`, `promptHistoryView`, `promptRangeStats`, `promptRecurringTransactions`, `promptSourceCategoryManagement`, plus input helpers. Stores accounts (`ACCOUNT`: name + password), wallets and transactions in binary files and reloads them on startup.|
|**Data**|`data.h/.cpp`|Binary serialization with `<fstream>`: generic `DATA::WriteData` / `ReadData`, length-prefixed `WriteString` / `ReadString`, and `WRITE::` / `READ::` functions for `Object`, `RecurringRecord`, and `ACCOUNT`.|
|**Date**|`date.h/.cpp`|`DATE::NumDay`, `getCurrentDate`, `LastDay`, `NextDay`, `NextMonth`, `AddMonths`, `longerOneMonth`, `compareDate`, with leap-year handling and end-of-month clamping.|

## Requirements

- A C++17-compatible compiler (`g++` or `clang++`)
- `make`
- Git (optional, for cloning)

## Build & Run

```bash
git clone https://github.com/MinhKien137/FinanceManager_CS160.git
cd FinanceManager_CS160
mkdir -p data # folder used for the binary data files
 
make          # build the executable (finance / finance.exe)
make run      # build (if needed) and run
make clean    # remove the executable
```

The Makefile detects the operating system automatically (`finance.exe` on Windows, `finance` on macOS/Linux). To use another compiler or custom flags:

```bash
make CXX=clang++
make CXXFLAGS="-Iinclude -std=c++17 -Wall -Wextra"
```

Or compile manually:

```bash
g++ -Iinclude -std=c++17 src/*.cpp -o finance
```

## Usage

> The program now runs the wallet session and wallet menu from `main.cpp`. The Dashboard and annual reports are not implemented yet; the flow below describes the intended behavior and will be updated as features land.

1. Launch the application and choose **Sign up** (create a wallet) or **Log in** (open an existing wallet).
2. The **Dashboard** shows the total balance and each wallet's balance.
3. Choose an action from the menu:
    - **Balance Inquiry** – show the wallet's current balance.
    - **Deposit / Withdraw** – record income or an expense (withdrawals are rejected if the balance is insufficient).
    - **History** – list recent transactions.
    - **Statistics** – time-based, wallet-based, and annual reports via range queries.
    - **Recurring Transactions** – create monthly rules with a start date and optional end date, and apply the due ones.
    - **Switch wallet / Exit.**
4. After each completed action the app returns to the Dashboard.
5. Data is saved automatically and reloaded the next time the app starts.

## AI Usage Declaration

This project made use of AI tools. Every usage is recorded in [`docs/AI_Declaration.md`](docs/AI_Declaration.md).

## Contributing / Git Workflow

- `main` holds the stable, merged code.
- Feature work happens on separate branches (e.g. `KienBranch`, `ThinhBranch`, `BaoBranch`, `TaiBranch`) and is merged into `main` through pull requests.
- **Every team member must commit their own work using their own GitHub account** – this is required by the course grading policy.
- Real personal finance data must **never** be committed. Runtime data is written to `data/`; make sure this folder (and `/local_data/`) is listed in `.gitignore`.