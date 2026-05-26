#pragma once
#pragma once
#include "CustomerRecord.h"
#include "AccountRecord.h"

public ref class BankData {
private:
    array<AccountRecord^>^ accounts;
    array<CustomerRecord^>^ custRecords;

public:
    void Init();
    double GetBalance(int accNum);
    void SetBalance(int accNum, double amount);

    array<CustomerRecord^>^ GetCustRecords();
};
