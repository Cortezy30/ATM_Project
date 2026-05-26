#pragma once
#include "BankAccount.h"

public ref class Customer {
private:
    int custNumber;
    BankAccount^ checkingAccnt;
    BankAccount^ savingsAccnt;

public:
    Customer(int custNum, BankData^ bank, CustomerRecord^ record);
    BankAccount^ GetCheckingAccnt();
    BankAccount^ GetSavingsAccnt();
};
