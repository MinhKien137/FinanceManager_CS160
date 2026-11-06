# Personal Finance Manager (FinanceManager_CS160)

A console-based **Personal Finance Manager** written in **C++17** for the *Introduction to Programming* final project (Department of Software Engineering, FIT – VNU-HCMUS). The application lets users record daily income and expenses, automate monthly recurring transactions, manage shared master data (wallets, income sources, expense categories), and view aggregated statistics. All data is persisted to disk between sessions.

> **Project status:** work in progress. The core data-structure layer (hashing, date utilities, BSTs, stack) is implemented; the application layer (entities, menus, persistence) is under development. See the [Roadmap](#roadmap) for the full checklist.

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

| Member                | Student ID | GitHub                                           | Responsibilities                                                                                                                                                               |
| --------------------- | ---------- | ------------------------------------------------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| Nguyen Ngoc Minh Kien | 26125043   | [@MinhKien137](https://github.com/MinhKien137)   | Implemented `bst`, `date`, `object`, and `use_tuple` (`include/` and `src/`); reviewed the other modules for consistency and integration.                                      |
| Huynh Phat Tai        | 26125067   | [@TaiVN2k8](https://github.com/TaiVN2k8)         | Implemented the `stack` module (`stack.h`, `stack.cpp`).                                                                                                                       |
| Phan Hoang Huy Thinh  | 26125077   | [@HuyThinh2009](https://github.com/HuyThinh2009) | Implemented the `hash` module (`hash.h`, `hash.cpp`).                                                                                                                          |
| Pham Nguyen Gia Bao   | 2612508    | [@eugen-4808](https://github.com/eugen-4808)     | Money-source management (wallets, income sources, expense categories) and user input handling. _Not started yet – depends on the data-structure modules above being finished._ |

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
├── Makefile              # Cross-platform build (Windows / macOS / Linux)
├── README.md
├── .gitignore
├── docs/
│   └── AI_Declaration.md # Log of all AI tool usage
├── include/              # Header files
│   ├── bst.h
│   ├── date.h
│   ├── hash.h
│   ├── object.h
│   ├── stack.h
│   └── use_tuple.h
└── src/                  # Implementations
    ├── bst.cpp
    ├── date.cpp
    ├── hash.cpp
    ├── main.cpp          # Entry point (application loop to be implemented)
    ├── object.cpp
    ├── stack.cpp
    └── use_tuple.cpp
```

As the application layer grows, entity and UI files (e.g. `Income`, `Expense`, `ExpenseCategory`, `IncomeSource`, `Wallet`, `UI`) will be added under `src/` and `include/`.

## Core Components

The current code base provides the building blocks used for storing records and answering time-range queries efficiently. Dates are represented as `std::tuple<int, int, int>` in the form `<year, month, day>`, so lexicographic comparison matches chronological order.

| Module            | Files              | Description                                                                                                                                                            |
| ----------------- | ------------------ | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Object**        | `object.h/.cpp`    | Basic record for wallets, income sources, and expense sources (`date`, `key`, `name`, `money`). `Trash()` returns a sentinel object (`"NOVALUE"`) for failed lookups.  |
| **Hash**          | `hash.h/.cpp`      | `HASH::Hash(name)` returns a triple of three independent string hashes, used as a unique key for each named entity.                                                    |
| **BST_KEY**       | `bst.h/.cpp`       | BST ordered by key. Records with the same key are merged into one node holding the total balance and the date of the latest update. Each node owns a `BST_DATE`.       |
| **BST_DATE**      | `bst.h/.cpp`       | BST ordered by date that keeps cumulative sums, so `GetRange(date1, date2)` returns the total money in a time interval. Supports the time-based and annual statistics. |
| **Stack**         | `stack.h/.cpp`     | Singly linked-list stack (`STACK`) with `Push`, `Pop`, `TOP`, `IsEmpty`, `Size`, `copy`                                                                                |
| **Date**          | `date.h/.cpp`      | `DATE::NumDay`, `DATE::LastDay`, `DATE::NextDay` with leap-year handling.                                                                                              |
| **Tuple helpers** | `use_tuple.h/.cpp` | Small debugging helpers (`TUPLE::Size`, `TUPLE::PrintTuple`).                                                                                                          |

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

> The interactive menu is not implemented yet. The section below describes the intended flow and will be updated as features land.

1. Launch the application – the **Dashboard** shows the total balance and each wallet's balance.
2. Choose an option from the navigation menu:
   - **Add Transaction** – record an income or expense.
   - **Recurring Transactions** – create monthly rules with a start date and optional end date.
   - **Settings / Master Data** – add, edit, or delete wallets, income sources, and expense categories.
   - **Statistics** – time-based, wallet-based, and annual reports.
3. After each completed action the app returns to the Dashboard.
4. Data is saved automatically and reloaded the next time the app starts.

## Roadmap

**Foundation**
- [x] Cross-platform Makefile
- [x] Date utilities (leap years, previous / next day)
- [x] Three-part string hashing for keys
- [x] Key-based and date-based BSTs (range-sum queries)
- [x] Linked-list stack
- [x] `.gitignore` and AI usage log

**Data model & storage**
- [ ] Entity classes: `Income`, `Expense`, `ExpenseCategory`, `IncomeSource`, `Wallet`, `RecurringTransaction`
- [ ] Custom dynamic array (pointers + `new`/`delete`) for all entity lists – no STL containers
- [ ] Store IDs internally and resolve to names for display
- [ ] Binary or XML serialization with `<fstream>`
- [ ] Automatic load on startup / save on exit

**Core features**
- [ ] Add / edit / delete wallets, income sources, and expense categories
- [ ] Record income and expense transactions (date, source/category, amount, wallet, description)
- [ ] Monthly recurring transactions (start date, optional end date, no duplicates per cycle)
- [ ] Apply due recurring transactions on application start

**Statistics & reporting**
- [ ] Time-based statistics (total income, total expense, net balance)
- [ ] Time & wallet-based statistics
- [ ] Annual income/expense overview (one or multiple years)
- [ ] Annual income breakdown by income source
- [ ] Annual expense breakdown by expense category

**User interface**
- [ ] Dashboard with total balance, wallet balances, and navigation menu
- [ ] Automatic return to Dashboard after each completed function
- [ ] Input validation and error messages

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
- Feature work happens on separate branches (e.g. `datastructure`, `testing`, `KienBranch`) and is merged into `main` through pull requests.
- **Every team member must commit their own work using their own GitHub account** – this is required by the course grading policy.
- Real personal finance data must **never** be committed. Keep runtime data in `/local_data/`, which is listed in `.gitignore`.
