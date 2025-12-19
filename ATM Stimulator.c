#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 5
#define MAX_TRANSACTIONS 100

// Transaction structure
typedef struct {
    char type[20];       // Deposit / Withdraw
    float amount;
    float balanceAfter;
} Transaction;

// Account structure
typedef struct {
    int pin;
    float balance;
    Transaction history[MAX_TRANSACTIONS];
    int transactionCount;
} Account;

// Function prototypes
void checkBalance(Account *acc);
void deposit(Account *acc);
void withdraw(Account *acc);
void showHistory(Account *acc);

int main() {
    // Demo users
    Account users[MAX_USERS] = {
        {1111, 1000.0, {}, 0},
        {2222, 1500.0, {}, 0},
        {3333, 500.0, {}, 0},
        {4444, 2000.0, {}, 0},
        {5555, 750.0, {}, 0}
    };

    int pin, choice, i, found = -1;

    printf("=== Welcome to ATM Simulator ===\n");
    printf("Enter your PIN: ");
    scanf("%d", &pin);

    // Authenticate user
    for (i = 0; i < MAX_USERS; i++) {
        if (users[i].pin == pin) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Invalid PIN. Access Denied.\n");
        return 0;
    }

    Account *currentUser = &users[found];

    do {
        printf("\n--- ATM Menu ---\n");
        printf("1. Check Balance\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Transaction History\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                checkBalance(currentUser);
                break;
            case 2:
                deposit(currentUser);
                break;
            case 3:
                withdraw(currentUser);
                break;
            case 4:
                showHistory(currentUser);
                break;
            case 5:
                printf("Thank you for using the ATM. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while(choice != 5);

    return 0;
}

void checkBalance(Account *acc) {
    printf("Your current balance is: ₹%.2f\n", acc->balance);
}

void deposit(Account *acc) {
    float amount;
    printf("Enter amount to deposit: ");
    scanf("%f", &amount);
    if (amount > 0) {
        acc->balance += amount;
        printf("₹%.2f deposited successfully.\n", amount);

        // Record transaction
        if (acc->transactionCount < MAX_TRANSACTIONS) {
            strcpy(acc->history[acc->transactionCount].type, "Deposit");
            acc->history[acc->transactionCount].amount = amount;
            acc->history[acc->transactionCount].balanceAfter = acc->balance;
            acc->transactionCount++;
        }
    } else {
        printf("Invalid deposit amount.\n");
    }
}

void withdraw(Account *acc) {
    float amount;
    printf("Enter amount to withdraw: ");
    scanf("%f", &amount);
    if (amount > 0 && amount <= acc->balance) {
        acc->balance -= amount;
        printf("₹%.2f withdrawn successfully.\n", amount);

        // Record transaction
        if (acc->transactionCount < MAX_TRANSACTIONS) {
            strcpy(acc->history[acc->transactionCount].type, "Withdraw");
            acc->history[acc->transactionCount].amount = amount;
            acc->history[acc->transactionCount].balanceAfter = acc->balance;
            acc->transactionCount++;
        }
    } else {
        printf("Insufficient balance or invalid amount.\n");
    }
}

void showHistory(Account *acc) {
    if (acc->transactionCount == 0) {
        printf("No transactions yet.\n");
        return;
    }
    printf("\n--- Transaction History ---\n");
    for (int i = 0; i < acc->transactionCount; i++) {
        printf("%d. %s ₹%.2f | Balance after: ₹%.2f\n",
               i+1,
               acc->history[i].type,
               acc->history[i].amount,
               acc->history[i].balanceAfter);
    }
}
