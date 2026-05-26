#pragma once

public ref class AccountRecord {
private:
    int accountNumber;
    double balance;

public:
    AccountRecord(int accNum, double bal);
    void SetBalance(double amount);
    double GetBalance();
    int GetNumber();
};
