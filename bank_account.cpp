// Bank Account Simulation
// A console program that simulates a bank account: deposit, withdraw
// and check the balance. Withdrawals larger than the balance are
// refused, and a full transaction history is printed at the end.

#include <iostream>  // for std::cin and std::cout
#include <iomanip>   // for std::setw, std::setprecision, std::fixed
#include <string>    // for std::string and std::getline
#include <vector>    // for std::vector (stores the transaction history)
#include <limits>    // for std::numeric_limits (used to clear bad input)

using namespace std;

// ---------- Transaction ----------

// One entry in the transaction history.
struct Transaction {
    string type;          // "Open", "Deposit", "Withdraw" or "Balance check"
    double amount;        // money involved (0 for a balance check)
    double balanceAfter;  // balance once this transaction is done
    string status;        // "Success" or "Failed: <reason>"
};

// ---------- BankAccount ----------

// Represents one bank account: who owns it, how much money it holds,
// and every transaction made on it.
class BankAccount {
private:
    string accountNumber;
    string holderName;
    double balance;
    vector<Transaction> history;

    // Adds one entry to the history. Private: only the account's own
    // methods record transactions, so the history can't be faked.
    void record(const string& type, double amount, const string& status) {
        history.push_back({type, amount, balance, status});
    }

public:
    // Creates the account with an opening deposit.
    BankAccount(const string& number, const string& name, double openingDeposit)
        : accountNumber(number), holderName(name), balance(openingDeposit) {
        record("Open", openingDeposit, "Success");
    }

    // Adds money to the account. The amount must be more than zero.
    bool deposit(double amount) {
        if (amount <= 0) {
            record("Deposit", amount, "Failed: amount must be positive");
            return false;
        }
        balance += amount;
        record("Deposit", amount, "Success");
        return true;
    }

    // Takes money out of the account.
    // Refused if the amount is not positive or is more than the balance.
    bool withdraw(double amount) {
        if (amount <= 0) {
            record("Withdraw", amount, "Failed: amount must be positive");
            return false;
        }
        if (amount > balance) {
            record("Withdraw", amount, "Failed: insufficient balance");
            return false;
        }
        balance -= amount;
        record("Withdraw", amount, "Success");
        return true;
    }

    // Returns the balance and logs the check in the history.
    double checkBalance() {
        record("Balance check", 0, "Success");
        return balance;
    }

    // Read-only getters.
    double getBalance() const { return balance; }
    string getHolderName() const { return holderName; }
    string getAccountNumber() const { return accountNumber; }

    // Prints every transaction in a formatted table.
    void printHistory() const {
        const int width = 78;
        cout << "\n" << string(width, '=') << "\n";
        cout << "TRANSACTION HISTORY\n";
        cout << "Account: " << accountNumber << "   Holder: " << holderName << "\n";
        cout << string(width, '=') << "\n";
        cout << left << setw(5) << "No." << setw(15) << "Type"
             << right << setw(12) << "Amount" << setw(14) << "Balance"
             << "   " << left << "Status\n";
        cout << string(width, '-') << "\n";

        cout << fixed << setprecision(2);
        for (size_t i = 0; i < history.size(); i++) {
            const Transaction& t = history[i];
            cout << left << setw(5) << (i + 1) << setw(15) << t.type << right;
            if (t.type == "Balance check") cout << setw(12) << "-";
            else                           cout << setw(12) << t.amount;
            cout << setw(14) << t.balanceAfter << "   " << left << t.status << "\n";
        }

        cout << string(width, '-') << "\n";
        cout << "Final balance: " << balance << "\n";
        cout << string(width, '=') << "\n";
    }
};

// ---------- Input helpers ----------

// Throws away whatever is left on the current input line.
void clearLine() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Reads a number (an amount of money).
// Keeps asking until the user types a number.
double readAmount(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearLine();
            return value;
        }
        cout << "  Please enter a number.\n";
        cin.clear();
        clearLine();
    }
}

// Reads a whole number between 'low' and 'high'.
int readChoice(const string& prompt, int low, int high) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= low && value <= high) {
            clearLine();
            return value;
        }
        cout << "  Please enter a number from " << low << " to " << high << ".\n";
        cin.clear();
        clearLine();
    }
}

// Reads a name that is not empty.
string readName(const string& prompt) {
    string name;
    while (true) {
        cout << prompt;
        getline(cin, name);
        if (name.find_first_not_of(" \t") != string::npos) return name;
        cout << "  Name cannot be empty.\n";
    }
}

// ---------- Main program ----------

int main() {
    cout << fixed << setprecision(2);
    cout << "==============================\n";
    cout << "    Bank Account Simulation   \n";
    cout << "==============================\n";

    // 1. Open the account.
    string name = readName("Account holder name: ");
    double opening = readAmount("Opening deposit: ");
    while (opening < 0) {
        cout << "  Opening deposit cannot be negative.\n";
        opening = readAmount("Opening deposit: ");
    }
    BankAccount account("ACC-1001", name, opening);
    cout << "\nAccount " << account.getAccountNumber() << " opened for "
         << account.getHolderName() << " with " << account.getBalance() << "\n";

    // 2. Menu loop: deposit, withdraw, check balance.
    while (true) {
        cout << "\n----------- Menu -----------\n";
        cout << "1. Deposit\n";
        cout << "2. Withdraw\n";
        cout << "3. Check balance\n";
        cout << "4. Exit and show history\n";
        int choice = readChoice("Choose an option (1-4): ", 1, 4);

        if (choice == 1) {
            double amount = readAmount("Amount to deposit: ");
            if (account.deposit(amount))
                cout << "Deposited " << amount << ". New balance: " << account.getBalance() << "\n";
            else
                cout << "Deposit failed: the amount must be more than zero.\n";
        } else if (choice == 2) {
            double amount = readAmount("Amount to withdraw: ");
            if (account.withdraw(amount))
                cout << "Withdrew " << amount << ". New balance: " << account.getBalance() << "\n";
            else if (amount <= 0)
                cout << "Withdrawal failed: the amount must be more than zero.\n";
            else
                cout << "Withdrawal failed: insufficient balance (available: "
                     << account.getBalance() << ").\n";
        } else if (choice == 3) {
            cout << "Current balance: " << account.checkBalance() << "\n";
        } else {
            break;
        }
    }

    // 3. Print the full transaction history before exiting.
    account.printHistory();
    cout << "\nThank you for banking with us!\n";
    return 0;
}
