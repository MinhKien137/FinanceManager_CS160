# Personal Finance Manager (FinanceManager_CS160)
 
A console-based **Personal Finance Manager** written in **C++17** for the *Introduction to Programming* final project (Department of Software Engineering, FIT – VNU-HCMUS). The application lets users record daily income and expenses, automate monthly recurring transactions, manage shared master data (wallets, income sources, expense categories), and view aggregated statistics. All data is persisted to disk between sessions.
 
> **Project status:** work in progress. The backend logic is largely in place (custom BSTs, a generic deque, hashing, date utilities, the transaction manager and the recurring-transaction manager), and the console wallet session (sign up / log in / balance inquiry / deposit) is implemented. The main application loop, dashboard, remaining menu actions and file persistence are still to be done. See the [Roadmap](#roadmap) for the full checklist.
 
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
- [Roadmap](#roadmap)
- [AI Usage Declaration](#ai-usage-declaration)
- [Contributing / Git Workflow](#contributing--git-workflow)
---
 
## Team & Work Division
 
| Member                | Student ID | GitHub                                           | Responsibilities                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  |
| --------------------- | ---------- | ------------------------------------------------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Nguyen Ngoc Minh Kien | 26125043   | [@MinhKien137](https://github.com/MinhKien137)   | Implemented `bst` (`BST_KEY`, `BST_DATE`), `date`, `object`, and `use_tuple` (`include/` and `src/`). Added the **rebuild** mechanism for `BST_DATE` (the tree is periodically rebuilt because records usually arrive in ascending date order, keeping insert and range-query time fast). Generalized `DEQUE` into a **template** so it can store any element type. Added the random helper functions (`Random.h/.cpp`). Reviewed the other modules for consistency and integration.                                                              |
| Huynh Phat Tai        | 26125067   | [@TaiVN2k8](https://github.com/TaiVN2k8)         | Implemented the original `stack` module and later converted it into the doubly linked `DEQUE` (`deque.h`, `deque.tpp`). Implemented `TransactionManager`, which manages wallets, income sources, and expense categories: recording income/expense transactions, wallet balances, and range queries (income by source, expense by category, wallet flow, total flow).                                                                                                                                                                              |
| Phan Hoang Huy Thinh  | 26125077   | [@HuyThinh2009](https://github.com/HuyThinh2009) | Implemented the `hash` module (`hash.h`, `hash.cpp`). Updated the `date` module with month arithmetic and date comparison (`NextMonth`, `longerOneMonth`, `compareDate`). Implemented `recurringTransactionManager`, which manages monthly recurring transactions: adding and deleting recurring income/expense rules, checking and applying every due monthly transaction up to the current date (respecting start/end dates and avoiding duplicates), and range queries over recurring transactions.                                            |
| Pham Nguyen Gia Bao   | 26125008   | [@eugen-4808](https://github.com/eugen-4808)     | Implemented `wallet_session` (`wallet_session.h`, `wallet_session.cpp`), the console input/output layer for user interaction: **sign up** (create a new wallet with an initial balance and date), **log in** (open an existing wallet by name), the wallet session that keeps the selected wallet active, input validation (dates checked against real month lengths, positive amounts, invalid-input recovery), **balance inquiry**, and **deposit**. Next: withdraw, transaction history, range statistics, and the recurring-transaction menu. |
 
**Collaboration tools:** GitHub (version control, mandatory).
## Features
 
### 1. Transaction Management
Record and manage daily income and expense transactions. The system stores **IDs** internally for logic processing, but always shows the corresponding **names** in the UI.
 
| Transaction | Fields |
| --- | --- |
| **Income** | Date · Income Source (stored as Source ID, shown as Source Name) · Amount · Wallet (stored as Wallet ID, shown as Wallet Name) · Description |
| **Expense** | Date · Expense Category (stored as Category ID, shown as Category Name) · Amount · Wallet (stored as Wallet ID, shown as Wallet Name) · Description |
 
### 2. Recurring Transactions
- Pre-create recurring income or expense transactions on a **monthly** basis.
- **Start date** is required; **end date** is optional (leave blank for indefinite recurrence).
- On application start, the system checks every recurring rule and adds the transaction for the **current month** if the conditions are met. A transaction is never added twice for the same cycle.
### 3. Master Data Management
Add, edit, and delete the shared lists used during data entry, so input stays consistent:
 
- **Expense Categories** – e.g. Food, Rent, Transportation (Category Code/ID + Category Name)
- **Income Sources** – e.g. Salary, Bonus, Savings Interest (Source Code/ID + Source Name)
- **Wallets** – e.g. Cash, Bank Account, Credit Card (Wallet Code/ID + Wallet Name)
### 4. Statistics & Reporting
 
| Report | Description |
| --- | --- |
| **Time-based statistics** | Total income, total expense, and net balance (income − expense) between two dates chosen by the user. |
| **Time & wallet-based statistics** | Total income/expense in a time range, broken down per wallet (e.g. how much the "Cash" wallet spent this month). |
| **Annual income/expense overview** | For one or more selected years: total income, total expense, and net balance. |
| **Annual income breakdown** | For one or more selected years: total income and the amount aggregated by each income source. |
| **Annual expense breakdown** | For one or more selected years: total expense and the amount aggregated by each expense category. |
 
### 5. Data Persistence
- All application data is serialized to a file in **binary** or **XML** format using `<fstream>`.
- Saved data is **loaded automatically** on startup, so nothing is lost when the application is closed and reopened.
### User Interface (Console / CLI)
- **Dashboard (main screen):** shown on launch, with the **total balance** across all wallets, the **balance of each wallet**, and a **navigation menu** (e.g. Add Transaction, Statistics, Settings).
- **Navigation flow:** after completing any function (e.g. saving a transaction or finishing a configuration), the app automatically returns to the Dashboard.
### Wallet Session (Sign up / Log in)
Users work inside a **wallet session**:
- **Sign up** creates a new wallet (unique name, initial balance, start date).
- **Log in** opens an existing wallet by name. The chosen wallet stays active for the whole session, and its name is hashed into a key used for all lookups.
- Inputs are guarded: numeric input is validated and the input buffer is cleared on bad text, dates are validated against real month lengths (including leap years), and amounts must be positive.
- The planned menu flow (balance inquiry, deposit, withdraw, history, range statistics, recurring transactions, switch wallet / exit) is described in [`ATM_Function.md`](ATM_Function.md).
## Technical Constraints
 
This project follows the course requirements:
 
- **Language:** C++ for all application logic.
- **Object modeling:** `struct` / `class` for key entities (Transaction, Category, Income Source, Wallet).
- **Custom dynamic arrays:** lists of objects are stored in manually managed dynamic arrays (`new` / `delete`).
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
│   ├── date.h
│   ├── deque.h
│   ├── hash.h
│   ├── object.h
│   ├── Random.h
│   ├── recurringTransactionManager.h
│   ├── TransactionManager.h
│   ├── use_tuple.h
│   └── wallet_session.h
└── src/                      # Implementations
    ├── bst.cpp
    ├── date.cpp
    ├── deque.tpp             # Template implementation, included by deque.h
    ├── hash.cpp
    ├── main.cpp              # Entry point (application loop to be implemented)
    ├── object.cpp
    ├── Random.cpp
    ├── recurringTransactionManager.cpp
    ├── TransactionManager.cpp
    ├── use_tuple.cpp
    └── wallet_session.cpp
```
 
## Core Components
 
Dates are represented as `std::tuple<int, int, int>` in the form `<year, month, day>`, so lexicographic comparison matches chronological order. Wallets, income sources, and expense categories are identified by the hash of their name.
 
The modules are layered as follows:
 
```
                wallet_session (console I/O)
                  │                    │
   one-time       │                    │   recurring
   transactions   │                    ▼   transactions
                  │        recurringTransactionManager
                  │                    │
                  ▼                    │ records each due
           TransactionManager ◄────────┘ monthly transaction
                  │
      ┌───────────┼───────────┐
      ▼           ▼           ▼
   BST_KEY     BST_DATE      DEQUE
      │
      ▼
 BST_DATE (one per key)
 
      Object · HASH · DATE · Random · TUPLE helpers
```
 
`wallet_session` talks to `TransactionManager` directly for one-time (non-recurring) transactions, and goes through `recurringTransactionManager` for recurring ones (the recurring menu is planned). `recurringTransactionManager` itself relies on `TransactionManager` to record every transaction it generates.
 
| Module                          | Files                                      | Description |
| ------------------------------- | ------------------------------------------ | ----------- |
| **Object**                      | `object.h/.cpp`                            | Basic record for wallets and transactions (`date`, `key`, `name`, `money`, `walletId`, `description`, `type`). `type` distinguishes wallet / income / expense (and their recurring variants). `Trash()` returns a sentinel object (`"NOVALUE"`, minimum `long long`) for failed lookups; `IsIncome()` / `IsExpense()` are type helpers. |
| **Hash**                        | `hash.h/.cpp`                              | `hasher.Hash(name)` returns a triple of three independent string hashes, used as a unique key for each named entity. |
| **BST_KEY**                     | `bst.h/.cpp`                               | BST ordered by key. Records with the same key are merged into one node holding the total balance and the date of the latest update. Each node owns a `BST_DATE`. |
| **BST_DATE**                    | `bst.h/.cpp`                               | BST ordered by date that keeps cumulative sums, so `GetRange(date1, date2)` returns the total money in a time interval. The tree is **rebuilt periodically** (every 1,000 insertions) to keep it balanced when dates arrive in ascending order. Supports the time-based and annual statistics. |
| **DEQUE**                       | `deque.h`, `deque.tpp`                     | Generic doubly linked list (`DEQUE<T>`) with `PushFront`, `PushBack`, `PopFront`, `PopBack`, `Front`, `Back`, `deleteNode`, `GetHead`, `GetNextNode`, `Size`, `IsEmpty`. Replaces the earlier stack module. Copying is disabled to prevent double-free errors. |
| **TransactionManager**          | `TransactionManager.h/.cpp`                | Central manager for wallets, income sources, and expense categories. Records income/expense transactions (validating wallet existence, amount, and sufficient balance for expenses), keeps a transaction history, and answers range queries: `getIncomeBySource`, `getExpenseByCategory`, `getWalletFlow`, `getTotalFlow`, `getWalletBalance`. |
| **recurringTransactionManager** | `recurringTransactionManager.h/.cpp`       | Manages monthly recurring income/expense rules (start date, optional end date, last applied date). `checkAll...Transaction` applies every due month through `TransactionManager`, never duplicates a cycle, and removes rules past their end date. Also provides range queries over recurring transactions. |
| **wallet_session**              | `wallet_session.h/.cpp`                    | Console interaction: `promptDate`, `promptWalletSession` (sign up / log in), `printBalanceInquiry`, `promptDeposit`. |
| **Date**                        | `date.h/.cpp`                              | `DATE::NumDay`, `LastDay`, `NextDay`, `NextMonth`, `longerOneMonth`, `compareDate`, with leap-year handling and end-of-month clamping. |
| **Random**                      | `Random.h/.cpp`                            | `rand(l, r)` and `RAND()` helper functions based on the system clock. |
| **Tuple helpers**               | `use_tuple.h/.cpp`                         | Small debugging helpers (`TUPLE::Size`, `TUPLE::PrintTuple`). |
 
## Requirements
 
- A C++17-compatible compiler (`g++` or `clang++`)
- `make`
- Git (optional, for cloning)
## Build & Run
 
```bash
git clone https://github.com/MinhKien137/FinanceManager_CS160.git
cd FinanceManager_CS160
 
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
 
> `main.cpp` is still a stub, so the program currently builds but does nothing when run. The wallet session and managers are implemented and will be wired into the main loop. The flow below describes the intended behavior and will be updated as features land.
 
1. Launch the application and choose **Sign up** (create a wallet) or **Log in** (open an existing wallet).
2. The **Dashboard** shows the total balance and each wallet's balance.
3. Choose an action from the menu:
   - **Balance Inquiry** – show the wallet's current balance and last update date.
   - **Deposit / Withdraw** – record income or an expense (withdrawals are rejected if the balance is insufficient).
   - **History** – list recent transactions.
   - **Statistics** – time-based, wallet-based, and annual reports via range queries.
   - **Recurring Transactions** – create or delete monthly rules with a start date and optional end date; due transactions are applied automatically on startup.
   - **Switch wallet / Exit.**
4. After each completed action the app returns to the Dashboard.
5. Data is saved automatically and reloaded the next time the app starts.
## Roadmap
 
**Foundation**
- [x] Cross-platform Makefile
- [x] Date utilities (leap years, previous / next day, next month, date comparison)
- [x] Three-part string hashing for keys
- [x] Key-based and date-based BSTs (range-sum queries)
- [x] Periodic rebuild of `BST_DATE` to keep operations fast
- [x] Generic doubly linked `DEQUE<T>` (replaced the stack)
- [x] Random helper functions
- [x] `.gitignore` and AI usage log
**Data model & storage**
- [x] `Object` record for wallets and transactions (income / expense / recurring variants)
- [x] Entities identified by hashed name; names kept for display
- [ ] Dedicated master-data entities with explicit IDs (income sources, expense categories, wallets)
- [ ] Custom dynamic array (pointers + `new`/`delete`) for entity lists – no STL containers
- [ ] Binary or XML serialization with `<fstream>`
- [ ] Automatic load on startup / save on exit
**Core features (backend)**
- [x] Create wallets with an initial balance (`initWallets`)
- [x] Record income and expense transactions (date, source/category, amount, wallet, description)
- [x] Expense validation (wallet exists, positive amount, sufficient balance)
- [x] Monthly recurring transactions (start date, optional end date, no duplicates per cycle)
- [x] Apply all due recurring transactions up to a given date
- [ ] Add / edit / delete wallets, income sources, and expense categories
- [ ] Apply due recurring transactions automatically on application start
**Statistics & reporting**
- [x] Range queries: total flow, wallet flow, income by source, expense by category
- [x] Range queries for recurring transactions
- [ ] Time-based statistics report (total income, total expense, net balance)
- [ ] Time & wallet-based statistics report
- [ ] Annual income/expense overview (one or multiple years)
- [ ] Annual income breakdown by income source
- [ ] Annual expense breakdown by expense category
- [ ] Transaction history display (`displayHistory`)
**User interface**
- [x] Wallet session: sign up / log in
- [x] Input guards: validated dates and amounts, recovery from invalid input
- [x] Balance inquiry and deposit
- [ ] Withdraw, history view, range statistics, and recurring-transaction menu
- [ ] Main application loop in `main.cpp` (switch wallet / exit)
- [ ] Dashboard with total balance, wallet balances, and navigation menu
- [ ] Automatic return to Dashboard after each completed function
**Submission deliverables**
- [ ] Testing (strategy, results, known issues and limitations)
- [ ] Report document (title page, overview, requirements, design/UML, implementation, testing, future improvements)
- [ ] Demo videos covering all functions, uploaded to YouTube
- [ ] Work division document
- [ ] Final zip file (`StudentId1_StudentId2.zip`)
## AI Usage Declaration
 
This project made use of AI tools. Every usage is recorded in [`docs/AI_Declaration.md`](docs/AI_Declaration.md).
 
## Contributing / Git Workflow
 
- `main` holds the stable, merged code.
- Feature work happens on separate branches (e.g. `datastructure`, `KienBranch`, `ThinhBranch`, `BaoBranch`, `TaiBranch`) and is merged into `main` through pull requests.
- **Every team member must commit their own work using their own GitHub account** – this is required by the course grading policy.
- Real personal finance data must **never** be committed. Keep runtime data in `/local_data/`, which is listed in `.gitignore`.
 