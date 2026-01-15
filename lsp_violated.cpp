#include <iostream>
#include <stdexcept>
using namespace std;

enum AccountType {
    SAVINGS,
    DEPOSIT,
    FIXED_DEPOSIT
};

void withdraw(AccountType accounttype) {
    if (accounttype == AccountType::FIXED_DEPOSIT) {
        throw logic_error("Withdraw not allowed for Fixed account type");
    }
    cout << "Money withdrawn\n";
}

int main() {
    try {
        withdraw(AccountType::DEPOSIT);
        withdraw(AccountType::SAVINGS); 
        withdraw(AccountType::FIXED_DEPOSIT);
    } catch (const logic_error& e){
        cerr << "Error: " << e.what() << "\n";
    }
    return 0;
}
