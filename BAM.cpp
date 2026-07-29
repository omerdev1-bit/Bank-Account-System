#include <iostream>
using namespace std;
class BankAccount
{
protected:
    string accountNumber;
    string accountHolder;
    double balance;

public:
    BankAccount(string an, string ah, double b)
    {
        accountNumber = an;
        accountHolder = ah;

        if (b < 0)
        {
            cout << "Warning: Initial balance cannot be negative. Setting balance to 0.0\n";
            balance = 0;
        }
        else
        {
            balance = b;
        }
    }
   virtual void display()
    {
        cout << "--- Account Details ---\n";
        cout << "Account Holder: " << accountHolder << "\n";
        cout << "Account Number: " << accountNumber << "\n";
        cout << "Current Balance: $" << balance << "\n";
        cout << "-----------------------\n";
    }
    double deposit(double amount)
    {
        if (amount > 0)
        {
            balance += amount;
            cout << "Successfully deposited: $" << amount << " | New Balance: $" << balance << endl;
        }
        else
        {
            cout << "Invalid deposit amount!" << endl;
            balance += 0;
        }
        return balance;
    }
     virtual double withdraw(double amount)
    {
        if (amount <= balance && amount > 0)
        {
            balance -= amount;
            cout << "Successfully withdrawn: $" << amount << " | New Balance: $" << balance << endl;
        }
        else
        {
            cout << "Insufficient balance or invalid amount!" << endl;
            balance -= 0;
        }
        return balance;
        
    }
    virtual ~BankAccount() {}
};
class SavingsAccount : public BankAccount
{
private:
    double interestRate;

public:
    SavingsAccount(double i, string an, string ah, double b) : BankAccount(an, ah, b)
    {
        interestRate = i;
    }
    double addInterest()
    {
        double interest = balance * interestRate;
        balance += interest;
        cout << "Interest Added: $" << interest << " | New Balance: $" << balance << endl;
        return balance;
    }
    void display() override {
        BankAccount::display();
        cout << "Interest Rate: " << interestRate * 100 << "%" << endl;
    }
};
class CheckingAccount : public BankAccount
{
private:
    double overdraftLimit;

public:
    CheckingAccount(double o, string an, string ah, double b) : BankAccount(an, ah, b)
    {

        overdraftLimit = o;
    }
    double withdraw(double amount) override
    {
        if (amount <= (balance + overdraftLimit) && amount > 0)
        {

            balance -= amount;
            cout << "Overdraft Withdrawal Successful: $" << amount << " | New Balance: $" << balance << endl;
        }
        
        else
        {
            balance -= 0;
          cout << "Exceeded overdraft limit or invalid amount!" << endl;
        }
        return balance;
    }
    void display() override {
        BankAccount::display(); 
        cout << "overdraftLimit: " << overdraftLimit << endl;
    }
    
};
int main()
{
    BankAccount* acc1 = new SavingsAccount(0.05, "S101", "Omer Bakri", 1000);
    BankAccount* acc2 = new CheckingAccount(300, "C102", "Omer Bakri", 100);

    cout << "\n=== Testing Savings Account ===" << endl;
    acc1->display(); // 

    cout << "\n=== Testing Checking Account ===" << endl;
    acc2->withdraw(400); 
    acc2->display();

    
    delete acc1;
    delete acc2;

    return 0;
}