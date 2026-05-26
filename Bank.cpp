#include "Bank.h"

Bank::Bank() 
{
    bankData = gcnew BankData();
    bankData->Init();
    custRecords = bankData->GetCustRecords();
}

Customer^ Bank::FindCustomer(int custNumber, int pin) 
{
    for each (CustomerRecord ^ record in custRecords) {
        if (record->GetCustNumber() == custNumber && record->GetPin() == pin) {
            return gcnew Customer(custNumber, bankData, record);
        }
    }
    return nullptr;
}
