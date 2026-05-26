#include "AccountRecord.h"

AccountRecord::AccountRecord(int accNum, double bal) {
    accountNumber = accNum;
    balance = bal;
}

void AccountRecord::SetBalance(double amount) {
    balance = amount;
}

double AccountRecord::GetBalance() {
    return balance;
}

int AccountRecord::GetNumber() {
    return accountNumber;
}
