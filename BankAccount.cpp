#include "BankAccount.h"

BankAccount::BankAccount(int accNum, BankData^ bank) 
{
    accountNumber = accNum;
    bankData = bank;
    balance = bank->GetBalance(accNum);
}

void BankAccount::Deposit(double amount) 
{
    balance += amount;
    StoreBalance();
}

void BankAccount::Withdraw(double amount) 
{
    if (balance >= amount) {
        balance -= amount;
        StoreBalance(); 
    }
}

double BankAccount::GetBalance() {
    return balance;
}

int BankAccount::GetNumber() 
{
    return accountNumber;
}

void BankAccount::StoreBalance() 
{
    bankData->SetBalance(accountNumber, balance);
}
