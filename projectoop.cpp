
#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <iomanip>
#include <limits>
using namespace std;

// ======================================
// 1. Base Class: Transaction
// ======================================

class Transaction
{
protected:
    string description;
    double amount;

public:
    Transaction(string desc, double amt)
    {
        description = desc;
        amount = amt;
    }

    virtual void display() const = 0;

    double getAmount() const
    {
        return amount;
    }

    virtual bool isExpense() const = 0;

    virtual ~Transaction() {}
};

// ======================================
// 2. Derived Class: Expense
// ======================================

class Expense : public Transaction
{
private:
    string category;

public:
    Expense(string desc, double amt, string cat)
        : Transaction(desc, amt)
    {
        category = cat;
    }

    void display() const override
    {
        cout << left << setw(15) << "Expense"
             << setw(20) << description
             << setw(15) << category
             << amount << " EGP" << endl;
    }

    bool isExpense() const override
    {
        return true;
    }
};

// ======================================
// 3. Derived Class: Income
// ======================================

class Income : public Transaction
{

public:
    Income(string desc, double amt)
        : Transaction(desc, amt)
    {
    }

    void display() const override
    {
        cout << left << setw(15) << "Income"
             << setw(20) << description
             << setw(15) << "-"
             << amount << " EGP" << endl;
    }

    bool isExpense() const override
    {
        return false;
    }
};

// ======================================
// 4. Main Class: ExpenseTracker
// ======================================

class ExpenseTracker
{
private:
    vector<unique_ptr<Transaction>> transactions;

    double budget;
    bool budgetSet;

public:
    ExpenseTracker()
    {
        budget = 0;
        budgetSet = false;
    }

    // Calculate total expenses
    double getTotalExpenses() const
    {
        double total = 0;

        for (const auto &t : transactions)
        {
            if (t->isExpense())
            {
                total += t->getAmount();
            }
        }

        return total;
    }

    // Calculate total income
    double getTotalIncome() const
    {
        double total = 0;

        for (const auto &t : transactions)
        {
            if (!t->isExpense())
            {
                total += t->getAmount();
            }
        }

        return total;
    }

    // Add a new expense
    void addExpense()
    {
        string desc;
        double amount;
        int choice;
        string category;

        cout << "\nEnter expense description: ";
        getline(cin, desc);

        cout << "Enter amount: ";
        cin >> amount;

        if (cin.fail() || amount <= 0)
        {
            cout << "Invalid amount!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        cout << "\nChoose Category:\n";
        cout << "1. Food\n";
        cout << "2. Transport\n";
        cout << "3. Shopping\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1)
            category = "Food";
        else if (choice == 2)
            category = "Transport";
        else if (choice == 3)
            category = "Shopping";
        else
        {
            cout << "Invalid category!\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        transactions.push_back(
            unique_ptr<Transaction>(
                new Expense(desc, amount, category)));

        cout << "\nExpense added successfully!\n";

        checkBudget();
    }

    // Add a new income
    void addIncome()
    {
        string desc;
        double amount;

        cout << "\nEnter income description: ";
        getline(cin, desc);

        cout << "Enter income amount: ";
        cin >> amount;

        if (cin.fail() || amount <= 0)
        {
            cout << "Invalid amount!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        transactions.push_back(
            unique_ptr<Transaction>(
                new Income(desc, amount)));

        cout << "\nIncome added successfully!\n";
    }

    // Display all transactions
    void showTransactions() const
    {
        if (transactions.empty())
        {
            cout << "\nNo transactions found!\n";
            return;
        }

        cout << "\n========== All Transactions ==========\n";

        cout << left << setw(15) << "Type"
             << setw(20) << "Description"
             << setw(15) << "Category"
             << "Amount\n";

        cout << "-----------------------------------------------\n";

        for (const auto &t : transactions)
        {
            t->display();
        }
    }

    // Set monthly budget
    void setBudget()
    {
        cout << "\nEnter your budget: ";
        cin >> budget;

        if (cin.fail() || budget <= 0)
        {
            cout << "Invalid budget!\n";
            budget = 0;
            budgetSet = false;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        budgetSet = true;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Budget set successfully!\n";
        checkBudget();
    }

    // Check budget limit
    void checkBudget() const
    {
        if (!budgetSet)
            return;

        if (getTotalExpenses() > budget)
        {
            cout << "\n*** WARNING! ***\n";
            cout << "You have exceeded your budget!\n";
        }
        else
        {
            cout << "Remaining budget: "
                 << budget - getTotalExpenses()
                 << " EGP\n";
        }
    }

    // Display financial summary
    void showSummary() const
    {
        double income = getTotalIncome();
        double expenses = getTotalExpenses();

        cout << fixed << setprecision(2);

        cout << "\n========== Financial Summary ==========\n";

        cout << "Total Income   : " << income << " EGP\n";
        cout << "Total Expenses : " << expenses << " EGP\n";
        cout << "Balance        : " << income - expenses << " EGP\n";

        if (budgetSet)
        {
            cout << "Your Budget    : " << budget << " EGP\n";
            cout << "Spent          : " << expenses << " EGP\n";
            checkBudget();
        }
        else
        {
            cout << "Budget         : Not set yet\n";
        }
    }
};

// ======================================
// 5. Main Function
// ======================================

int main()
{

    ExpenseTracker tracker;
    int choice;

    do
    {
        cout << "\n=================================\n";
        cout << "     SMART EXPENSE TRACKER\n";
        cout << "=================================\n";

        cout << "1. Add Expense\n";
        cout << "2. Add Income\n";
        cout << "3. Show All Transactions\n";
        cout << "4. Show Financial Summary\n";
        cout << "5. Set Budget\n";
        cout << "6. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cout << "Invalid input! Enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {

        case 1:
            tracker.addExpense();
            break;

        case 2:
            tracker.addIncome();
            break;

        case 3:
            tracker.showTransactions();
            break;

        case 4:
            tracker.showSummary();
            break;

        case 5:
            tracker.setBudget();
            break;

        case 6:
            cout << "\nThank you for using Smart Expense Tracker!\n";
            break;

        default:
            cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}