#pragma once
#include "BankData.h"

public ref class BankAccount {
private:
    int accountNumber;
    double balance;
    BankData^ bankData;

public:
    BankAccount(int accNum, BankData^ bank);
    void Deposit(double amount);
    void Withdraw(double amount);
    double GetBalance();
    int GetNumber();
    void StoreBalance();
};
