# Personal Finance Manager (FinanceManager_CS160)

A console-based **Personal Finance Manager** written in **C++17** for the _Introduction to Programming_ final project (Department of Software Engineering, FIT – VNU-HCMUS). The application lets users record daily income and expenses, automate monthly recurring transactions, manage shared master data (wallets, income sources, expense categories), and view aggregated statistics. All data is persisted to disk between sessions.

> **Project status:** complete. The backend (custom BSTs, generic deque, custom dynamic array, hashing, date utilities, the transaction manager, the recurring-transaction manager and the binary serialization module) and the console UI are implemented end to end, and `main.cpp` runs the whole application: looping startup music, a session menu with the **Dashboard** (total balance and each wallet's balance), sign up / log in (password hidden with `*` and stored only as a hash), automatic application of due recurring transactions, and the wallet menu (balance, deposit, withdraw, history, range statistics, recurring transactions and their statistics, source & category management, wallet settings). **Overall statistics** (date range and annual reports for one or more years) are available from the session menu. Accounts, wallets, transactions, recurring rules and the recurring history are saved to and loaded from binary files, and every edit or deletion of a wallet, source or category is written back to disk.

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
- [Testing](#testing)
- [AI Usage Declaration](#ai-usage-declaration)
- [Contributing / Git Workflow](#contributing--git-workflow)

---

## Team & Work Division

|Member|Student ID|GitHub|Responsibilities|
|---|---|---|---|
|Nguyen Ngoc Minh Kien|26125043|[@MinhKien137](https://github.com/MinhKien137)|Main developer of `bst` (`BST_KEY`, `BST_DATE`) and `data` (binary serialization). Wrote the initial versions of `date` and `object`. Generalized `DEQUE` into a template so it can store any element type. Added the missing UI parts (viewing wallet information and the wallet settings menu for editing wallets), made the startup-music code work on macOS, and added screen clearing when moving between UI sections. Reviewed all modules, fixed bugs in the remaining files, and debugged the last remaining bugs of the whole project before submission. Wrote test cases TC-41 to TC-46 and kept `README.md` and `tests/TestCases.md` up to date with the final code.|
|Huynh Phat Tai|26125067|[@TaiVN2k8](https://github.com/TaiVN2k8)|Implemented `deque` (the original doubly linked list) and `TransactionManager` (wallets, income sources, expense categories, transactions, range queries). Extended `object` with the features the managers need. Added the hidden password input (every typed character is shown as `*` instead of the real password, a security measure) for sign up / log in / change password, added the startup background music to the app, and implemented the annual reports (overview, income breakdown by source, expense breakdown by category).|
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
- The system checks every recurring rule and adds the transactions that are due if the conditions are met. This happens right after a rule is created and again every time a user logs in. A transaction is never added twice for the same cycle. Day-of-month drift is avoided (a rule created on the 31st is clamped to the last day of shorter months).
- **Recurring statistics:** the total of recurring income from one source, or recurring expense in one category, between two dates (all wallets). Every applied recurring transaction is also kept in `data/recurring_history.bin`, so these statistics survive a restart, even after the rule ended or was deleted.
- Deleting or renaming an income source / expense category also deletes or renames the recurring rules (and the recurring history) that use it, so a removed source can never be applied again. Renaming or deleting a wallet does the same for its rules.

### 3. Master Data Management

Add, edit, and delete the shared lists used during data entry, so input stays consistent:

- **Expense Categories** – e.g. Food, Rent, Transportation (Category Code/ID + Category Name)
- **Income Sources** – e.g. Salary, Bonus, Savings Interest (Source Code/ID + Source Name)
- **Wallets** – e.g. Cash, Bank Account, Credit Card (Wallet Code/ID + Wallet Name)

The add / edit / delete operations are implemented in `TransactionManager`. In the console, wallets can be edited (name / description) and deleted from _Wallet settings_, and income sources and expense categories can be **renamed or deleted** from _Source & category management_ (new sources and categories are created automatically when a transaction uses them). Deleting asks for confirmation and removes every transaction and recurring rule that uses the item, in all wallets. The names `ALL`, `NOVALUE` and `Initial Balance` are reserved.

The opening balance of a wallet is recorded as its **first deposit / withdrawal**, under the fixed source / category `Initial Balance`, so it shows up in the history and in the annual reports.

### 4. Statistics & Reporting

|Report|Description|
|---|---|
|**Time-based statistics**|Total income, total expense, and net balance (income − expense) between two dates chosen by the user. Available for all wallets in _Overall statistics_ (session menu).|
|**Time & wallet-based statistics**|Total income/expense in a time range, broken down per wallet (e.g. how much the "Cash" wallet spent this month). Available in the wallet menu as _Get range stats_.|
|**Annual income/expense overview**|For one or more selected years: total income, total expense, and net balance. Available in _Overall statistics_.|
|**Annual income breakdown**|For one or more selected years: total income and the amount aggregated by each income source. Available in _Overall statistics_.|
|**Annual expense breakdown**|For one or more selected years: total expense and the amount aggregated by each expense category. Available in _Overall statistics_.|

### 5. Data Persistence

- All application data is serialized to a file in **binary** format using `<fstream>` (`data` module).
- Saved data is **loaded automatically** on startup, so nothing is lost when the application is closed and reopened.
- Implemented for **accounts** (`data/account.bin`), **wallets** (`data/wallet.bin`), **transactions** (`data/tx.bin`), **recurring rules** (`data/recurring.bin`) and the **history of applied recurring transactions** (`data/recurring_history.bin`). Income sources and expense categories are rebuilt from the saved transactions. Renaming or deleting a source or category, and editing or deleting a wallet (including its transactions, recurring rules and account), rewrite the affected files so the change survives a restart. Passwords are never stored in clear text (see _Wallet Session_).

### User Interface (Console / CLI)

- **Dashboard (main screen):** shown on launch and every time the session menu appears, with the **total balance** across all wallets, the **balance of each wallet**, and a **navigation menu** (Sign up, Log in, Overall statistics, Exit; after logging in, the wallet menu gives access to transactions, statistics, recurring transactions and settings).
- **Navigation flow:** after completing a function (e.g. saving a transaction or finishing a configuration), the app returns to its menu, and leaving the wallet menu returns to the session menu with the updated Dashboard.
- **Screen clearing:** the console is cleared when moving into another section, so each screen shows only its own content.
- **Startup music:** a background track (`assets/music/startup.mp3`) plays in a loop while the app is running (Windows: MCI with `repeat`; macOS: `afplay` restarted in a loop). If it cannot be played the app simply continues without sound.

### Wallet Session (Sign up / Log in)

Users work inside a **wallet session**:

- **Sign up** creates a new wallet (unique name, password, initial balance, description) and logs in right away.
- **Log in** opens an existing wallet by name, with a limited number of attempts. The chosen wallet stays active for the whole session, and its name is hashed into a key used for all lookups.
- **Passwords are protected:** each typed character is shown as `*` (terminal echo is turned off on macOS/Linux, `_getch` is used on Windows), Backspace works, and arrow / escape keys are ignored. The password is stored in `data/account.bin` only as its hash (`hasher.Hash`), never in clear text, and login compares the hash of what was typed with the stored hash.
- Inputs are guarded: numeric input is validated and the input buffer is cleared on bad text, dates are validated against real month lengths (including leap years), amounts must be positive and are capped (at most 1,000,000,000,000,000 per transaction), and end of input (Ctrl+D / Ctrl+Z) exits cleanly.
- **Transaction date:** when depositing or withdrawing, the user types the date as `YYYY MM DD` (`-` or `/` also work), or presses Enter (or types `t` / `today`) to use today's date, which the program reads from the system clock. Invalid dates (such as 30 February) are rejected and asked again.
- **Session menu:** Sign up · Log in · Overall statistics (all wallets) · Exit.
- **Wallet menu:** Balance inquiry · Deposit · Withdraw · History view · Get range stats · Recurring transaction management · Source & category management · Wallet settings · Back to session menu (switch wallet) · Exit.
- **Wallet settings:** Edit wallet (name / description) · Change password · Delete wallet (confirmed by typing the wallet name; its transactions, recurring rules and account are removed) · Back.
- **Overall statistics menu:** Statistics by date range · Annual income / expense overview · Annual income breakdown (by source) · Annual expense breakdown (by category) · Back. Annual reports accept one or more years (e.g. `2025 2026`).
- **Recurring menu:** Add recurring income · Add recurring expense · Delete recurring transaction · Recurring statistics (by source / category) · Back. Due recurring transactions are applied when a rule is created and automatically after logging in.
- **Source & category menu:** Delete income source · Delete expense category · Rename income source · Rename expense category · Back. Deleting requires typing `DELETE`; renaming also updates the recurring rules that use the name.
- The menu flow and input guards are described in [`docs/ATM_Function.md`](docs/ATM_Function.md).

## Technical Constraints

This project follows the course requirements:

- **Language:** C++ for all application logic.
- **Object modeling:** `struct` / `class` for key entities (Transaction, Category, Income Source, Wallet).
- **Custom dynamic arrays:** lists of objects are stored in manually managed dynamic structures (`new` / `delete`), such as the template classes `DEQUE<T>` and `ARRAY<T>`.
- **No STL containers:** `std::vector`, `std::list`, `std::map`, etc. are **not** allowed. `std::string` is permitted for text.
- **File I/O:** `<fstream>` for binary or XML storage.
- **UI:** console-based interface using standard input/output.

## Project Structure

```
FinanceManager_CS160/
├── Makefile                  # Cross-platform build (Windows / macOS / Linux)
├── README.md
├── .gitignore
├── assets/
│   └── music/
│       └── startup.mp3       # Startup background music
├── docs/
│   ├── AI_Declaration.md     # Log of all AI tool usage
│   ├── ATM_Function.md       # Design notes: wallet session menu flow and input guards
│   └── ai_logs/              # AI interaction logs, one file per member
├── tests/
│   ├── TestCases.md          # 46 documented test cases
│   ├── run_tests.sh          # Automated runner
│   ├── inputs/               # Scripted keyboard input for each test case
│   └── expected/             # Expected output rules for each test case
├── include/                  # Header files
│   ├── account.h
│   ├── array.h
│   ├── bst.h
│   ├── data.h
│   ├── date.h
│   ├── deque.h
│   ├── hash.h
│   ├── object.h
│   ├── recurringTransactionManager.h
│   ├── startup_music.h
│   ├── TransactionManager.h
│   └── wallet_session.h
└── src/                      # Implementations
    ├── account.cpp
    ├── array.tpp             # Template implementation, included by array.h
    ├── bst.cpp
    ├── data.cpp
    ├── date.cpp
    ├── deque.tpp             # Template implementation, included by deque.h
    ├── hash.cpp
    ├── main.cpp              # Entry point (music, session menu, recurring check, wallet menu)
    ├── object.cpp
    ├── recurringTransactionManager.cpp
    ├── startup_music.cpp
    ├── TransactionManager.cpp
    └── wallet_session.cpp
```

At runtime the application also creates binary files under `data/` (`account.bin`, `wallet.bin`, `tx.bin`, `recurring.bin`, `recurring_history.bin`).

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
 
          Object · HASH · DATE · ARRAY
```

`wallet_session` talks to `TransactionManager` directly for one-time (non-recurring) transactions, and goes through `recurringTransactionManager` for recurring ones. `recurringTransactionManager` itself relies on `TransactionManager` to record every transaction it generates, and also keeps its own `BST_KEY` / `BST_DATE` trees and `DEQUE` lists for recurring income, expenses, and history. `wallet_session` uses the `DATA` module to save and load accounts, wallets and transactions, and `recurringTransactionManager` uses it to save and load recurring rules. `main.cpp` also starts the `StartupMusic` player before the first menu.

|Module|Files|Description|
|---|---|---|
|**Object**|`object.h/.cpp`|Basic record for wallets and transactions (`date`, `key`, `name`, `money`, `walletId`, `description`, `type`). `type` is `0` for wallet, `1` for income and `2` for expense. `Trash()` returns a sentinel object (`"NOVALUE"`, minimum `long long`) for failed lookups; `IsIncome()` / `IsExpense()` are type helpers.|
|**Hash**|`hash.h/.cpp`|`hasher.Hash(name)` returns a triple of three independent string hashes, used as a unique key for each named entity and for the stored password hash.|
|**BST_KEY**|`bst.h/.cpp`|BST ordered by key. Records with the same key are merged into one node holding the total balance and the date of the latest update. Supports `get`, `GetRange`, `DeleteNode`, and `DeleteAll`. Each node owns a `BST_DATE`.|
|**BST_DATE**|`bst.h/.cpp`|Tree over encoded dates (year / month / day packed into a fixed 23-bit code) that keeps cumulative income and expense sums, so `GetRange(date1, date2, type)` returns the total money in a time interval in constant depth, regardless of insertion order. Supports the time-based and annual statistics.|
|**DEQUE**|`deque.h`, `deque.tpp`|Generic doubly linked list (`DEQUE<T>`) with `PushFront`, `PushBack`, `PopFront`, `PopBack`, `Front`, `Back`, `deleteNode`, `GetHead`, `GetNextNode`, `Size`, `IsEmpty`. Copying is disabled to prevent double-free errors.|
|**TransactionManager**|`TransactionManager.h/.cpp`|Central manager for wallets, income sources, and expense categories. `initWallets`, `recordIncome` / `recordExpense` (validating wallet existence, reserved names, the amount and the allowed balance range), transaction history, add / edit / delete for wallets, income sources and expense categories, and range queries: `getIncomeBySource`, `getExpenseByCategory`, `getTransactionByWallet`, `getNetBalanceByWallet`, `getTotalIncome`, `getTotalExpense`, `getTotalFlow`, `getWalletBalance`, `getTotalBalanceWallets`. `displayHistory()` prints a wallet's transactions in a date range as a table with a summary line, and `DisplayAnnualOverview` / `DisplayAnnualIncomeBreakdown` / `DisplayAnnualExpenseBreakdown` print the annual reports for a list of years.|
|**recurringTransactionManager**|`recurringTransactionManager.h/.cpp`|Manages monthly recurring income/expense rules (`RecurringRecord`: start date, optional end date, last applied date, original day, number of months done). `checkAll...Transaction` applies every due month through `TransactionManager`, never duplicates a cycle, and removes rules past their end date. A new rule is applied immediately. Users can delete a rule early with `deleteRecurring...ByUser`, and `removeRulesBy...` / `rename...InRules` / `removeWalletRules` / `renameWalletInRules` keep rules and history consistent when a source, category or wallet is deleted or renamed. Rules are saved to / loaded from `data/recurring.bin`, and every applied transaction is appended to `data/recurring_history.bin` (`loadRecurringHistory` rebuilds the trees on startup). `getRecurringIncomeBySource` / `getRecurringExpenseByCategory` return the recurring totals in a date range.|
|**wallet_session**|`wallet_session.h/.cpp`|Console interaction: `promptWalletSession` (session menu with the Dashboard, sign up / log in), `promptWalletMenu`, `printBalanceInquiry`, `promptDeposit`, `promptWithdraw` (both ask the date through `promptTransactionDate`), `promptHistoryView`, `promptRangeStats`, `promptRecurringTransactions` (add / delete / statistics), `promptSourceCategoryManagement` (delete / rename), `promptWalletSettings` (edit / change password / delete), `promptOverallStatistics` and `promptYears` (annual reports), `readPasswordMarked` (hidden password input), `ClearScreen`, plus formatting helpers (`printDashboard`, `moneyStr`, `printRow`). Stores accounts (`ACCOUNT`: name + password hash), wallets and transactions in binary files, reloads them on startup, and rewrites the files when a wallet, source or category is edited or deleted.|
|**Account**|`account.h/.cpp`|`ACCOUNT` (wallet name and password hash) and the global `accountDeque`; `findAccountInDeque` looks an account up by name during log in and sign up.|
|**Data**|`data.h/.cpp`|Binary serialization with `<fstream>`: generic `DATA::WriteData` / `ReadData`, length-prefixed `WriteString` / `ReadString`, and `WriteTuple` / `ReadTuple` for hash keys and dates, and `WRITE::` / `READ::` functions for `Object`, `RecurringRecord`, and `ACCOUNT`.|
|**ARRAY**|`array.h`, `array.tpp`|Generic dynamic array (`ARRAY<T>`) built on `new` / `delete`, with `PushBack`, `PopBack`, `Insert`, `Erase`, `Reserve`, `Resize`, `Clear`, `Size`, `operator[]` and `at`, and deep copy. Used for the list of years in the annual reports.|
|**StartupMusic**|`startup_music.h/.cpp`|Plays the startup track. Windows uses MCI (`winmm`); macOS runs `/usr/bin/afplay` in a loop inside a child process group (the path separators are normalized and the file is searched relative to the working directory and the executable's folder, so it plays from any directory). `stop()` ends the music when the program exits.|
|**Date**|`date.h/.cpp`|`DATE::NumDay`, `getCurrentDate`, `LastDay`, `NextDay`, `NextMonth`, `AddMonths`, `longerOneMonth`, `compareDate`, with leap-year handling and end-of-month clamping.|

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

The `data/` folder for the binary files is created automatically on first use; no data file is shipped, and the app starts with an empty state. The Makefile detects the operating system automatically (`finance.exe` on Windows, linked with `-lwinmm` for the music; `finance` on macOS/Linux). Run the program from the project folder so that `assets/music/startup.mp3` can be found (on macOS, `afplay` is built in; if no audio player is available the app just runs without sound). To use another compiler or custom flags:

```bash
make CXX=clang++
make CXXFLAGS="-Iinclude -std=c++17 -Wall -Wextra"
```

Or compile manually:

```bash
g++ -Iinclude -std=c++17 src/*.cpp -o finance
```

## Usage

1. Launch the application. The **Dashboard** shows the total balance and each wallet's balance, followed by the session menu: **Sign up**, **Log in**, **Overall statistics** or **Exit**.
2. **Sign up** (wallet name, hidden password, initial balance, description) creates a wallet and logs in; **Log in** opens an existing wallet. Due recurring transactions are applied automatically after logging in.
3. Choose an action from the wallet menu:
    - **Balance Inquiry** – show the wallet's current balance.
    - **Deposit / Withdraw** – record income or an expense on a chosen date (press Enter for today); a withdrawal larger than the balance asks for confirmation before the wallet goes negative.
    - **History view** – list the wallet's transactions in a date range.
    - **Get range stats** – income, expense, and net change of the wallet in a date range.
    - **Recurring transaction management** – create monthly rules with a start date and optional end date, delete a rule, or see recurring totals by source / category.
    - **Source & category management** – rename or delete income sources and expense categories (recurring rules follow).
    - **Wallet settings** – edit the wallet name / description, change the password, or delete the wallet.
    - **Back / Exit** – return to the session menu to switch wallet, or leave the program.
4. **Overall statistics** (session menu) shows totals for all wallets by date range, plus annual overview, income breakdown by source and expense breakdown by category for one or more years.
5. Each section starts on a clean screen, and the app returns to its menus after each action.
6. Data is saved automatically and reloaded the next time the app starts.

## Testing

46 test cases are documented in [`tests/TestCases.md`](tests/TestCases.md) and can be run automatically:

```bash
bash tests/run_tests.sh   # macOS / Linux / Windows Git Bash
```

Each case feeds a scripted input file to the program inside a temporary working directory, so real `data/*.bin` files are never touched, and checks the output against the rules in `tests/expected/`.

## AI Usage Declaration

This project made use of AI tools. Every usage is recorded in [`docs/AI_Declaration.md`](docs/AI_Declaration.md), and the full interaction logs of each member are in [`docs/ai_logs/`](docs/ai_logs/).

## Contributing / Git Workflow

- `main` holds the stable, merged code.
- Feature work happens on separate branches (e.g. `KienBranch`, `ThinhBranch`, `BaoBranch`, `TaiBranch`) and is merged into `main` through pull requests.
- **Every team member must commit their own work using their own GitHub account** – this is required by the course grading policy.
- Real personal finance data must **never** be committed. Runtime data is written to `data/` (`*.bin` files); `.gitignore` already excludes `/data/*.bin`, `/local_data/`, build outputs, `.DS_Store` and `.obsidian`.