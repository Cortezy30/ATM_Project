#pragma once

public ref class CustomerRecord {
private:
    int custNumber;
    int pin;
    int checking;
    int savings;

public:
    CustomerRecord(int custNum, int pin, int checking, int savings);
    int GetCustNumber();
    int GetPin();
    int GetChecking();
    int GetSavings();
};

