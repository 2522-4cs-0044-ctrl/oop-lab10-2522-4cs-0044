
#include <iostream>
#include <string>
using namespace std;

// MODEL
class BankAccount {
private:
    string owner;
    double balance;

public:
    BankAccount() {
        owner = "Dilpazeer Khan";
        balance = 0;
    }

    bool deposit(double amount) {
        if (amount <= 0) {
            return false;
        }
        balance = balance + amount;
        return true;
    }

    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) {
            return false;
        }
        balance = balance - amount;
        return true;
    }

    string getOwner() {
        return owner;
    }

    double getBalance() {
        return balance;
    }
};

// VIEW
class AccountView {
public:
    int showMenu() {
        int choice;
        cout << "\n1.Deposit 2.Withdraw 3.Balance 0.Exit\n";
        cout << "Choice: ";
        cin >> choice;
        return choice;
    }

    double askAmount() {
        double amount;
        cout << "Amount: ";
        cin >> amount;
        return amount;
    }

    void showBalance(string owner, double balance) {
        cout << owner << " has Rs. " << balance << endl;
    }

    void showMessage(string message) {
        cout << message << endl;
    }
};

// CONTROLLER
class AccountController {
private:
    BankAccount &account;
    AccountView &view;

public:
    AccountController(BankAccount &a, AccountView &v)
        : account(a), view(v) {
    }

    void run() {
        int choice;

        do {
            choice = view.showMenu();

            if (choice == 1) {
                double amount = view.askAmount();

                if (account.deposit(amount))
                    view.showMessage("Deposit Successful!");
                else
                    view.showMessage("Invalid Amount!");
            }
            else if (choice == 2) {
                double amount = view.askAmount();

                if (account.withdraw(amount))
                    view.showMessage("Withdrawal Successful!");
                else
                    view.showMessage("Invalid Amount or Low Balance!");
            }
            else if (choice == 3) {
                view.showBalance(
                    account.getOwner(),
                    account.getBalance()
                );
            }
            else if (choice != 0) {
                view.showMessage("Invalid Choice!");
            }

        } while (choice != 0);
    }
};

int main() {
    BankAccount account;
    AccountView view;
    AccountController controller(account, view);

    controller.run();

    return 0;
}
