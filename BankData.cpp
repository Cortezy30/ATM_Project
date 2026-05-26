#include "BankData.h"

void BankData::Init() {
    accounts = gcnew array<AccountRecord^>(6);
    custRecords = gcnew array<CustomerRecord^>(3);

    accounts[0] = gcnew AccountRecord(1001, 500.0); // Checking
    accounts[1] = gcnew AccountRecord(1002, 1000.0); // Savings
    accounts[2] = gcnew AccountRecord(1003, 100);   //Checking
    accounts[3] = gcnew AccountRecord(1004, 0);     // Savings
    accounts[4] = gcnew AccountRecord(1005, 0);     //Checking
    accounts[5] = gcnew AccountRecord(1006, 10000); //Savings

    custRecords[0] = gcnew CustomerRecord(1234, 4321, 1001, 1002);  // Customer 1
    custRecords[1] = gcnew CustomerRecord(6789,2345, 1003, 1004);   //Custoner 2
    custRecords[2] = gcnew CustomerRecord(1011, 1213, 1005, 1006);  //Customer 3
    


}

double BankData::GetBalance(int accNum) {
    for each (AccountRecord ^ acc in accounts) {
        if (acc->GetNumber() == accNum)
            return acc->GetBalance();
    }
    return -1;
}

void BankData::SetBalance(int accNum, double amount) {
    for each (AccountRecord ^ acc in accounts) {
        if (acc->GetNumber() == accNum) {
            acc->SetBalance(amount);
            return;
        }
    }
}

array<CustomerRecord^>^ BankData::GetCustRecords() {
    return custRecords;
}
