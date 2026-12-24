# Bank Account Simulation

A C++ console program that simulates a bank account. You can deposit, withdraw and check the balance. It refuses withdrawals larger than the available balance and prints a full transaction history at the end.

## Features

- Open an account with a holder name and an opening deposit
- Deposit, withdraw and check the balance from a menu
- Withdrawals larger than the balance are refused, and so are amounts of zero or less
- Every transaction, failed ones included, is recorded with the balance after it
- A formatted transaction history and the final balance are printed on exit
- A `BankAccount` class holds the account's fields and methods. The `balance` and `history` are private, so they can only change through `deposit()` and `withdraw()`.

## Technologies Used

- **Language:** C++ (C++11 or later)
- **Concepts:** classes and structs, encapsulation (private fields, public methods), `std::vector`
- **Standard libraries:** `<iostream>`, `<iomanip>`, `<string>`, `<vector>`, `<limits>`
- **Compiler:** g++ (MinGW on Windows, GCC on Linux) or any standard C++ compiler

## Program Structure

| Part | What it does |
|------|--------------|
| `struct Transaction` | One history entry: type, amount, balance after, status |
| `class BankAccount` | Fields: account number, holder name, balance, history |
| `deposit(amount)` | Adds money if the amount is positive |
| `withdraw(amount)` | Takes money out only if it is positive and not more than the balance |
| `checkBalance()` | Returns the balance and logs the check |
| `printHistory()` | Prints every transaction in a table |

## Setup Instructions

1. **Install a C++ compiler** (if you don't have one):
   - Windows: install [MinGW-w64](https://www.mingw-w64.org/) and add its `bin` folder to your PATH
   - Linux: `sudo apt install g++`
   - macOS: `xcode-select --install`

2. **Clone the repository:**
   ```bash
   git clone https://github.com/ankitdey-cyber/bank_management_system.git
   cd bank_management_system
   ```

3. **Compile:**
   ```bash
   g++ -Wall -std=c++11 -o bank_account bank_account.cpp
   ```

4. **Run:**
   - Windows: `.\bank_account.exe`
   - Linux / macOS: `./bank_account`

## Example Transaction History

```
==============================================================================
TRANSACTION HISTORY
Account: ACC-1001   Holder: Ankit Dey
==============================================================================
No.  Type                 Amount       Balance   Status
------------------------------------------------------------------------------
1    Open                1000.00       1000.00   Success
2    Deposit              500.00       1500.00   Success
3    Withdraw            2000.00       1500.00   Failed: insufficient balance
4    Withdraw             300.00       1200.00   Success
5    Deposit              -20.00       1200.00   Failed: amount must be positive
6    Balance check             -       1200.00   Success
------------------------------------------------------------------------------
Final balance: 1200.00
==============================================================================
```

## GitHub Repository

https://github.com/ankitdey-cyber/bank_management_system
