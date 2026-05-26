#include "CustomerRecord.h"

CustomerRecord::CustomerRecord(int custNum, int pin, int checking, int savings) {
    this->custNumber = custNum;
    this->pin = pin;
    this->checking = checking;
    this->savings = savings;
}

int CustomerRecord::GetCustNumber() 
{ 
    return custNumber;
}
int CustomerRecord::GetPin()
{ 
    return pin; 
}
int CustomerRecord::GetChecking() 
{ 
    return checking; 
}
int CustomerRecord::GetSavings()
{ 
    return savings;
}
