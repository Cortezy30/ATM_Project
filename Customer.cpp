#include "Customer.h"

Customer::Customer(int custNum, BankData^ bank, CustomerRecord^ record)
{
    custNumber = custNum;
    checkingAccnt = gcnew BankAccount(record->GetChecking(), bank);
    savingsAccnt = gcnew BankAccount(record->GetSavings(), bank);
}

BankAccount^ Customer::GetCheckingAccnt() 
{ 
    return checkingAccnt; 
}
BankAccount^ Customer::GetSavingsAccnt()
{
    return savingsAccnt;
}
