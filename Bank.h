#pragma once
#include "BankData.h"
#include "Customer.h"

public interface class BankInterface {
    Customer^ FindCustomer(int custNumber, int pin);
};

public ref class Bank : public BankInterface {
private:
    BankData^ bankData;
    array<CustomerRecord^>^ custRecords;

public:
    Bank();
    virtual Customer^ FindCustomer(int custNumber, int pin);
};
