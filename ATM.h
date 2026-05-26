#pragma once

public enum class State { START, PIN, ACCOUNT, TRANSACT };
public enum class AccountType { CHECKING, SAVINGS };

public ref class ATM {
private:
    State state;
    int customerNumber;
    AccountType selectedAccount;

public:
    ATM();

    void Reset();
    void SetCustomerNumber(int number);
    int GetCustomerNumber();

    void SetState(State newState);
    State GetState();

    void SelectAccount(AccountType account);
    AccountType GetSelectedAccount();
};
