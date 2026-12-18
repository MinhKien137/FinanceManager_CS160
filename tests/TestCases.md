# Test Cases — Personal Finance Manager (`FinanceManager_CS160`)

## 1. Test Execution Summary

- **Total test cases:** 46 (`TC-01` – `TC-46`)
- **Passed:** 46 / 46 (100%)
- **Failed:** 0
- **Test runner:** [`tests/run_tests.sh`](run_tests.sh) (executes `./finance < tests/inputs/<tc>.txt` inside an isolated temporary working directory per test case so real `data/*.bin` files are never modified).
- **How to run:**
  ```bash
  # From project root (macOS / Linux / Windows Git Bash)
  bash tests/run_tests.sh
  ```
- **Expected-file rule syntax (`tests/expected/*.txt`):**
  - Normal line: required substring that must appear in the stripped output.
  - `!text`: forbidden substring that must **not** appear in the output.
  - `=N:text`: `text` must appear **exactly `N` times** in the output.

### Coverage by Feature Group

| # | Feature Group | Test Case IDs | Count | Passed |
| :-: | :--- | :--- | :-: | :-: |
| 1 | Sign Up & Log In (Auth & Password) | `TC-01` – `TC-06` | 6 | 6 / 6 |
| 2 | Deposit & Withdraw | `TC-07` – `TC-13` | 7 | 7 / 7 |
| 3 | History, Balance & Wallet Range Stats | `TC-14` – `TC-17` | 4 | 4 / 4 |
| 4 | Recurring Transactions | `TC-18` – `TC-23` | 6 | 6 / 6 |
| 5 | Income Sources & Expense Categories | `TC-24` – `TC-28` | 5 | 5 / 5 |
| 6 | Wallet Settings | `TC-29` – `TC-32` | 4 | 4 / 4 |
| 7 | Overall Statistics & Annual Reports | `TC-33` – `TC-37` | 5 | 5 / 5 |
| 8 | Binary Persistence & Startup Safety | `TC-38` – `TC-40` | 3 | 3 / 3 |
| 9 | Mixed Scenarios with Chosen Transaction Dates | `TC-41` – `TC-46` | 6 | 6 / 6 |
| | **Total** | **`TC-01` – `TC-46`** | **46** | **46 / 46** |

---

## 2. Detailed Test Cases (`TC-01` – `TC-46`)

> **Transaction date prompt.** Every deposit and withdraw asks for a date (`YYYY MM DD`, or Enter / `t` / `today` for today). In `tests/inputs/`, the blank line right after the amount (after the `y` of an overdraft confirmation) is that Enter, so the transaction uses today's date. Cases that use an explicit date are described below.

### Group 1: Sign Up & Log In (6 cases)

| ID | Feature | Steps & Inputs (`tests/inputs/`) | Expected Result (Hand-Calculated) | Actual Result | Status |
| :--- | :--- | :--- | :--- | :--- | :-: |
| `TC-01` | Valid sign up & balance inquiry | [`tc01.txt`](inputs/tc01.txt): Sign up wallet `Cash`, password `pass123`, opening balance `1000`, description `"Daily cash"`, check balance | Prints `Wallet [Cash] created. Logged in successfully.` and `Current Balance: 1000` | Matched all assertions; exit code `0` | **PASS** |
| `TC-02` | Empty & reserved wallet names | [`tc02.txt`](inputs/tc02.txt): Enter `""`, `ALL`, `NOVALUE`, then valid wallet `ValidW` (`500`) | Rejects empty name (`Wallet name cannot be empty.`), rejects `ALL`/`NOVALUE` (`Invalid name`), creates `ValidW` with balance `500` | Matched all assertions; exit code `0` | **PASS** |
| `TC-03` | Duplicate wallet name | [`tc03.txt`](inputs/tc03.txt): Create `Cash`, return to session menu, try signing up `Cash` again, then `cancel` | Prints `Wallet [Cash] is already taken. Try another name.` and returns cleanly | Matched all assertions; exit code `0` | **PASS** |
| `TC-04` | 5 failed login attempts lockout | [`tc04.txt`](inputs/tc04.txt): Create `Cash` (`rightpass`), log out, attempt login with 5 wrong passwords (`w1`..`w5`) | Counts down `4 attempt(s) left` to `1 attempt(s) left`, then prints `Too many failed attempts.` and returns to session menu | Matched all assertions; exit code `0` | **PASS** |
| `TC-05` | Masked password (`*`) & hashed storage | [`tc05.txt`](inputs/tc05.txt): Sign up `SecWallet` with password `abc123` (`6` chars); inspect stdout and `data/account.bin` | Displays `******`; creates `data/account.bin` containing only the hash (plain text `abc123` must not appear in `account.bin`) | Displayed `******`; `abc123` absent from `data/account.bin` | **PASS** |
| `TC-06` | `EOF` (`Ctrl+D`) during password entry | [`tc06.txt`](inputs/tc06.txt): Enter Sign up → wallet name `EofWallet` → immediate `EOF` at password prompt | Exits cleanly with `Ending transaction session.` and exit code `0`; does **not** loop printing `Password cannot be empty.` | Exited cleanly with code `0`; no retry loop | **PASS** |

### Group 2: Deposit & Withdraw (7 cases)

| ID | Feature | Steps & Inputs (`tests/inputs/`) | Expected Result (Hand-Calculated) | Actual Result | Status |
| :--- | :--- | :--- | :--- | :--- | :-: |
| `TC-07` | Valid deposit & withdraw | [`tc07.txt`](inputs/tc07.txt): Init `1000`, deposit `+500` (`Salary`), withdraw `-300` (`Food`), check balance | `1000 + 500 - 300 = 1200` → `Current Balance: 1200` | `Current Balance: 1200` | **PASS** |
| `TC-08` | Zero & negative deposit amounts | [`tc08.txt`](inputs/tc08.txt): Init `1000`, enter deposit `0`, then `-200`, then valid `250` (`Bonus`) | Rejects `0` and `-200` (`Invalid amount`), accepts `250` → `Current Balance: 1250` | `Current Balance: 1250` | **PASS** |
| `TC-09` | Non-numeric text for deposit/withdraw | [`tc09.txt`](inputs/tc09.txt): Init `1000`, deposit `abc` → `100`; withdraw `xyz` → `50` | Clears stream error on `abc`/`xyz`, prints invalid amount prompts, computes `1000 + 100 - 50 = 1050` | `Current Balance: 1050` | **PASS** |
| `TC-10` | Deposit exceeding `MAX_MONEY` (`10^15`) | [`tc10.txt`](inputs/tc10.txt): Init `1000`, deposit `1000000000000001` (`10^15 + 1`) | Prints `Failed to record deposit.`, balance stays `1000` | Rejected; `Current Balance: 1000` | **PASS** |
| `TC-11` | Overdraft withdraw cancelled (`N`) | [`tc11.txt`](inputs/tc11.txt): Init `500`, withdraw `800`, answer `N` to `Continue? (y/N)` | Prints `WARNING: this withdrawal (800) is larger than the current balance (500).` and `Withdraw cancelled.`, balance stays `500` | Cancelled; `Current Balance: 500` | **PASS** |
| `TC-12` | Overdraft withdraw confirmed (`y`) | [`tc12.txt`](inputs/tc12.txt): Init `500`, withdraw `800`, answer `y`, category `Rent` | Prints `Withdraw recorded successfully.`, balance becomes `500 - 800 = -300` | `Current Balance: -300` | **PASS** |
| `TC-13` | Reserved source/category names blocked | [`tc13.txt`](inputs/tc13.txt): Deposit with `ALL`, `NOVALUE`, `Initial Balance` → `Freelance` (`+100`); withdraw with `ALL`, `Initial Balance` → `Coffee` (`-50`) | Rejects all reserved names (`Invalid source/category`), accepts valid names → `1000 + 100 - 50 = 1050` | Reserved names rejected; `Current Balance: 1050` | **PASS** |

### Group 3: History, Balance & Wallet Range Stats (4 cases)

| ID | Feature | Steps & Inputs (`tests/inputs/`) | Expected Result (Hand-Calculated) | Actual Result | Status |
| :--- | :--- | :--- | :--- | :--- | :-: |
| `TC-14` | History table & summary row | [`tc14.txt`](inputs/tc14.txt): Init `1000`, deposit `+500` (`Salary`), withdraw `-400` (`Food`), view history `2020-01-01`..`2030-12-31` | Lists `Salary`, `Food`, `Initial Balance` and prints `Summary: 3 record(s) | Income: +1500 | Expense: -400 | Net Flow: +1100 | Init: 1` | Exact summary matched | **PASS** |
| `TC-15` | Invalid calendar dates & reversed range | [`tc15.txt`](inputs/tc15.txt): History view with `2025 02 29` (non-leap), `2026 13 01`, then reversed `2026 12 31`..`2026 01 01`, then valid range | Prints `Invalid start date` and `Start date cannot be after end date.`, then displays `1 record(s)` | Matched all prompts & final summary | **PASS** |
| `TC-16` | Empty date range in history | [`tc16.txt`](inputs/tc16.txt): Init `1000` (today), query history `2020-01-01`..`2020-12-31` | `Summary: 0 record(s) | Income: +0 | Expense: +0 | Net Flow: +0 | Init: 0` | Exact zero summary matched | **PASS** |
| `TC-17` | Wallet range stats (reversed then valid) | [`tc17.txt`](inputs/tc17.txt): Init `1000`, `+500`, `-400`, Option 5 (`Get range stats`) with reversed range then `2020-01-01`..`2030-12-31` | Rejects reversed range, then prints `Total Income: 1500`, `Total Expense: 400`, `Net Balance Change: 1100` | Exact totals matched | **PASS** |

### Group 4: Recurring Transactions (6 cases)

| ID | Feature | Steps & Inputs (`tests/inputs/`) | Expected Result (Hand-Calculated) | Actual Result | Status |
| :--- | :--- | :--- | :--- | :--- | :-: |
| `TC-18` | Past start date applies immediately | [`tc18.txt`](inputs/tc18.txt): Init `0`, add recurring income `500` from `2026-10-01` (no end date, `Allowance`), check recurring stats & balance | Applies Oct, Nov, Dec 2026 immediately (`3 × 500 = 1500`) → `Recurring income from source [Allowance]: 1,500`, `Current Balance: 1500` | Matched `1,500` and `1500` | **PASS** |
| `TC-19` | Day-31 clamping to short months | [`tc19.txt`](inputs/tc19.txt): Init `1000`, add recurring expense `100` from `2026-01-31` to `2026-04-30` (`Sub`), view history & balance | Generates `2026-01-31`, `2026-02-28`, `2026-03-31`, `2026-04-30` (no day drift); `1000 - 400 = 600` | All 4 clamped dates present; `Current Balance: 600` | **PASS** |
| `TC-20` | Expired end-date rule auto-deletes | [`tc20.txt`](inputs/tc20.txt): Add recurring income `200` (`2026-01-01`..`2026-03-01`, `Grant`), check stats, then attempt manual deletion | Applies 3 cycles (`600`), auto-deletes expired rule (delete reports `not found`), stats still show `600` | Stats `600`; rule already removed | **PASS** |
| `TC-21` | Re-login / restart does not double-apply | [`tc21_1.txt`](inputs/tc21_1.txt) + [`tc21_2.txt`](inputs/tc21_2.txt): Phase 1 creates `Allowance` (`500` from `2026-10-01`); Phase 2 restarts app & logs in | `doneMonths` prevents re-applying Oct–Dec 2026 → balance stays `1500` (not `3000`), recurring stats stay `1,500` | Balance `1500`; recurring stats `1,500` | **PASS** |
| `TC-22` | Invalid recurring amount (`0`) & `endDate < startDate` | [`tc22.txt`](inputs/tc22.txt): Enter amount `0` → `100`, start `2026-05-01`, end `2026-04-01` → `2026-05-01` | Prints `Invalid amount` and `End date cannot be before start date.`, then succeeds | Matched both validation errors & success | **PASS** |
| `TC-23` | Delete recurring rule & preserve stats | [`tc23.txt`](inputs/tc23.txt): Create `PartTime` (`300` from `2026-11-01` = `600`), try deleting `NoSuchSrc`, then delete `PartTime`, query stats | Reports not found for `NoSuchSrc`, deletes `PartTime`, recurring stats still return `600` | Deleted cleanly; stats retained `600` | **PASS** |

### Group 5: Income Sources & Expense Categories (5 cases)

| ID | Feature | Steps & Inputs (`tests/inputs/`) | Expected Result (Hand-Calculated) | Actual Result | Status |
| :--- | :--- | :--- | :--- | :--- | :-: |
| `TC-24` | Rename income source cascades to recurring rules | [`tc24.txt`](inputs/tc24.txt): Create recurring `Salary` (`400` from `2026-11-01` = `800`), rename `Salary` → `MainSalary`, check recurring stats | Prints `Income source renamed to [MainSalary].`, `1 recurring rule(s) were updated`, stats under `MainSalary` = `800` | Renamed & synced; stats = `800` | **PASS** |
| `TC-25` | Rename category to existing duplicate | [`tc25.txt`](inputs/tc25.txt): Record `Food` and `Rent`, attempt renaming `Food` → `Rent` | Prints `[Rent] already exists. Choose another name.` | Rejected duplicate rename | **PASS** |
| `TC-26` | Delete source cancelled on wrong confirmation | [`tc26.txt`](inputs/tc26.txt): Deposit `500` (`Salary`), choose Delete source `Salary`, type `delete` (lowercase) | Prints `Action cancelled.`; balance stays `500` | Cancelled; `Current Balance: 500` | **PASS** |
| `TC-27` | Delete category (`DELETE`) cascades to transactions & rules | [`tc27.txt`](inputs/tc27.txt): Init `1000`, recurring expense `Gym` (`150` from `2026-11-01` → balance `700`), delete `Gym` with `DELETE` | Deletes `Gym`, removes 1 recurring rule & all `Gym` expenses, restores balance back to `1000` | Deleted + 1 rule removed; `Current Balance: 1000` | **PASS** |
| `TC-28` | Reserved names blocked in Source/Category menu | [`tc28.txt`](inputs/tc28.txt): In Delete source, enter `ALL`, `NOVALUE`, `Initial Balance`, then valid `Bonus` (cancel) | Rejects all 3 reserved names (`Invalid source name to delete, please enter again.`) | All reserved names rejected | **PASS** |

### Group 6: Wallet Settings (4 cases)

| ID | Feature | Steps & Inputs (`tests/inputs/`) | Expected Result (Hand-Calculated) | Actual Result | Status |
| :--- | :--- | :--- | :--- | :--- | :-: |
| `TC-29` | Edit description & rename wallet | [`tc29.txt`](inputs/tc29.txt): Create `Cash` (`1000`), update description only, then rename `Cash` → `MainCash`, log in as `MainCash` | Prints `Wallet description updated.`, then `Wallet renamed to [MainCash]. Please log in again.`, login succeeds with balance `1000` | Description & rename succeeded; balance `1000` | **PASS** |
| `TC-30` | Rename wallet to duplicate name | [`tc30.txt`](inputs/tc30.txt): Create `WalletA` & `WalletB`, attempt renaming `WalletB` → `WalletA` | Prints `Wallet name [WalletA] is not available.` | Duplicate rename rejected | **PASS** |
| `TC-31` | Change password validation & update | [`tc31.txt`](inputs/tc31.txt): Wrong current password, same-as-old new password, mismatched confirmation, then valid `newpass`; re-login with `newpass` | Prints all 3 validation messages, then `Password changed successfully.`, re-login succeeds | All guards verified; login with `newpass` passed | **PASS** |
| `TC-32` | Delete wallet (wrong confirm then exact name) | [`tc32.txt`](inputs/tc32.txt): Create `KeepW` (`1000`) & `TempW` (`500`), try deleting `TempW` with `WrongName` (cancelled), then `TempW` | Cancels on `WrongName`, deletes `TempW` on exact match; Dashboard total drops to `1,000` and `TempW` disappears | Deleted cleanly; Dashboard shows `1,000` without `TempW` | **PASS** |

### Group 7: Overall Statistics & Annual Reports (5 cases)

| ID | Feature | Steps & Inputs (`tests/inputs/`) | Expected Result (Hand-Calculated) | Actual Result | Status |
| :--- | :--- | :--- | :--- | :--- | :-: |
| `TC-33` | Global range stats across positive & negative wallets | [`tc33.txt`](inputs/tc33.txt): `W1` (`+1000`, deposit `+500`), `W2` (`-300`, withdraw `-200`), Overall stats `2020-01-01`..`2030-12-31` | `Total Income : 1,500`, `Total Expense: 500`, `Net Flow : 1,000` (`1500 - 500 = 1000`) | Exact totals matched | **PASS** |
| `TC-34` | Multi-year annual overview (`2025 2026`) | [`tc34.txt`](inputs/tc34.txt): `AnnW` (`+1000` init, `+500` Salary, `-200` Food in 2026), Annual Overview for `2025 2026` | `2025 \| +0 \| +0 \| +0` and `2026 \| +1500 \| +200 \| +1300` (includes opening balance) | Exact table rows matched | **PASS** |
| `TC-35` | Annual income & expense breakdowns | [`tc35.txt`](inputs/tc35.txt): `BrkW` (`+1000` init, `+500` Salary, `-200` Food), Income breakdown & Expense breakdown for `2026` | Income breakdown lists `Initial Balance` & `Salary` (`Total +1500`); Expense breakdown lists `Food` (`Total +200`) | Matched both breakdown tables | **PASS** |
| `TC-36` | Duplicate year deduplication (`2026 2026`) | [`tc36.txt`](inputs/tc36.txt): `DupY` (`1000`), Annual Overview for `2026 2026` | Deduplicates `2026` → row `2026 \| +1000 \| +0 \| +1000` appears **exactly once** | Verified exact count `= 1` | **PASS** |
| `TC-37` | Invalid years & year with no records | [`tc37.txt`](inputs/tc37.txt): Enter `abc`, `0`, `10000`, then `2020` in Annual Income Breakdown | Rejects `abc`, `0`, `10000` (`Invalid year [...]`); prints `No income records found in selected years.` for `2020` | Matched all errors & empty-year notice | **PASS** |

### Group 8: Binary Persistence & Startup Safety (3 cases)

| ID | Feature | Steps & Inputs (`tests/inputs/`) | Expected Result (Hand-Calculated) | Actual Result | Status |
| :--- | :--- | :--- | :--- | :--- | :-: |
| `TC-38` | Full persistence across restart | [`tc38_1.txt`](inputs/tc38_1.txt) + [`tc38_2.txt`](inputs/tc38_2.txt): Phase 1 creates `PersistW` (`1000`), `+500`, `-200`, recurring `Interest` (`100` × 2 = `200`, total `1500`); Phase 2 restarts & logs in | Dashboard shows `1,500`, `Current Balance: 1500`, recurring stats from `recurring_history.bin` = `200` | All persisted data restored accurately | **PASS** |
| `TC-39` | Startup with missing `data/` directory | [`tc39.txt`](inputs/tc39.txt): Launch in clean directory with no `data/` folder, sign up `FreshW` (`750`) | Displays `(no wallet yet - choose 1 to create your first one)`, auto-creates `data/wallet.bin`, balance `750` | Clean startup; `data/wallet.bin` created | **PASS** |
| `TC-40` | Corrupted / truncated `.bin` files | [`tc40.txt`](inputs/tc40.txt): Pre-seed truncated garbage bytes in `data/tx.bin` and `data/account.bin`, launch & exit | Does not crash (exit code `0`), renders Dashboard, exits cleanly | Exit code `0`; no crash | **PASS** |

### Group 9: Mixed Scenarios with Chosen Transaction Dates (6 cases)

Ranges in these cases stay before the day the opening balance is recorded (the system date), so the results do not depend on the day the tests are run.

| ID | Feature | Steps & Inputs (`tests/inputs/`) | Expected Result (Hand-Calculated) | Actual Result | Status |
| :--- | :--- | :--- | :--- | :--- | :-: |
| `TC-41` | Chosen dates, separators and invalid dates | [`tc41.txt`](inputs/tc41.txt): Init `2000`; deposits `1500` (`2026 01 05`), `300` (`2026-01-20`), `700` (`2026,03,01`); withdraws `200` (`2026/01/12`), `50`, `120` (`2026 03 15`); the `50` is first entered with `2026 02 30`, `2026 13 01`, `abc`, `2026 2`, then `2026 02 10`; balance, two history ranges, range stats | 4 invalid dates rejected; balance `2000+1500+300-200-50+700-120 = 4130`; Jan: income `1800`, expense `200`, net `1600`; Feb–Mar: income `700`, expense `170`, net `530`; range stats Jan–Mar: `2500` / `370` / `2130` | All assertions matched | **PASS** |
| `TC-42` | Leap year, year boundary, today shortcuts | [`tc42.txt`](inputs/tc42.txt): Init `0`; deposits `1000` (`2025 12 31`), `2000` (`2026 01 01`); withdraw `500` first with `2026 02 29` and `2027 02 29` (not leap years), then `2028 02 29`; deposits `300` with `t`, `100` with Enter, `50` with `today`, `25` with `t now` (rejected) then `2026 06 15`; history, range stats and annual overview | 3 invalid dates rejected; balance `1000+2000-500+300+100+50+25 = 2975`; `2025-12-01`..`2026-01-31`: `2` records, income `3000`; annual overview `2025 \| +1000 \| +0 \| +1000` and `2028 \| +0 \| +500 \| -500` | All assertions matched | **PASS** |
| `TC-43` | Two wallets, overdraft, overall statistics | [`tc43.txt`](inputs/tc43.txt): `W1` (`1000`) and `W2` (`500`); 2025 deposits `400` / `600` / `800`, withdraws `150` / `250` / `100` / `300`; withdraw `2000` from `W2` cancelled with `n`, then confirmed with `y` (balance `-1100`); overall range stats, annual income and expense breakdown for `2025` | Range: income `1800`, expense `2800`, net `-1000`; income breakdown Salary `1200`, Bonus `600`; expense breakdown Debt `2000`, Travel `300`, Food `250`, Rent `250`; `Initial Balance` does not appear in 2025 | All assertions matched | **PASS** |
| `TC-44` | Dated entries with recurring, rename and delete | [`tc44.txt`](inputs/tc44.txt): Init `1000`; deposits `500` (`2026 01 10`), `200` (`2026 02 10`); withdraw `100` (`2026 01 15`, `Food`); recurring expense `50` (`Sub`) from `2026 01 31` to `2026 03 31`; rename source `Salary` to `Wage`; delete category `Food` | Recurring adds `2026-01-31`, `2026-02-28`, `2026-03-31`; balance `1000+500+200-100-150 = 1450`; rename keeps dates and amounts; after deleting `Food` history has `5` records and balance `1550` | All assertions matched | **PASS** |
| `TC-45` | Chosen dates survive a restart | [`tc45_1.txt`](inputs/tc45_1.txt) + [`tc45_2.txt`](inputs/tc45_2.txt): Phase 1 `Keep` (`3000`), deposits `500` (`2026 05 01`), `250` (`2026-05-20`), withdraws `400` (`2026/05/05`), `99` (`2026 06 31` rejected, then `2026 06 30`); Phase 2 logs in again, views history and range stats, withdraws `10` on `2026 07 01` | Balance `3251` before and after restart; `May`–`Jun` history: `4` records, income `750`, expense `499`; May range stats: `750` / `400` / `350`; after the new withdraw balance `3241` | All dates restored; all assertions matched | **PASS** |
| `TC-46` | Full-year dated scenario, long output | [`tc46.txt`](inputs/tc46.txt): Wallet `Mega` (init `5000`) with `34` dated transactions over all `12` months of `2025` (`Salary` and `Rent` each month, plus `Freelance`, `Gift`, `Bonus`, `Food`, `Transport`; invalid dates `2025 02 29`, `2025 03 32`, `2025 11 31` rejected first); wallet `Side` (init `200`) with `3` transactions; `16` history views (4 quarters, 12 months), `24` range stats (quarters, halves, months, running totals), overall statistics, annual overview and income / expense breakdown for `2025` | `Mega` balance `5000+38850-15590 = 28260`, `Side` balance `200+500-200 = 500`; year `2025` for both wallets: income `39350`, expense `15790`, net `23560`; every transaction appears in its quarter view and its month view; per-period totals match the hand-calculated tables (about `2300` output lines, `200` assertions in `tests/expected/tc46.txt`) | All `200` assertions matched | **PASS** |

---

## 3. Notes & Defects Found During Testing

1. **Redirected stdin buffering fix (`src/wallet_session.cpp`):** During initial automated test execution (`./finance < tests/inputs/tc01.txt`), `readSingleCharNoEcho()` called `_getch()` (Windows console-only) / `std::getchar()` (C stdio stream), which conflicted with `std::cin`'s buffered input when stdin was redirected from a file. Adding a non-TTY fallback (`if (!_isatty(_fileno(stdin))) return std::cin.get();` on Windows and `if (!isatty(STDIN_FILENO)) return std::cin.get();` on POSIX) enabled deterministic redirected-input testing on both Windows and macOS while leaving interactive terminal masking (`_getch()` / `TermiosGuard`) completely unchanged.
2. **Interactive-only behaviors (verified manually & in demo videos):** Live terminal arrow-key filtering (`ESC [ A` / Windows scan code `224`), real-time Backspace redraw (`\b \b`), and audible looping of `assets/music/startup.mp3` (Windows MCI / macOS `afplay`) are additionally verified interactively on real consoles and recorded in the feature demo videos.