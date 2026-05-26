#include "ATM.h"

ATM::ATM() {
    Reset();
}

void ATM::Reset() {
    state = State::START;
    customerNumber = 0;
}

void ATM::SetCustomerNumber(int number) {
    customerNumber = number;
    state = State::PIN;
}

int ATM::GetCustomerNumber() {
    return customerNumber;
}

void ATM::SetState(State newState) {
    state = newState;
}

State ATM::GetState() {
    return state;
}

void ATM::SelectAccount(AccountType account) {
    selectedAccount = account;
    state = State::TRANSACT;
}

AccountType ATM::GetSelectedAccount() {
    return selectedAccount;
}
