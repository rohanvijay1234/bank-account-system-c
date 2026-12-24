#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define STATEMENT_FILE "statement.txt"

struct Address {
    char street[100];
    char city[50];
    char state[50];
    char zip[20];
};

struct Account {
    int accountNumber;
    char holderName[100];
    struct Address address;
    double balance;
    int txCount;
};

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void getTimestamp(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", t);
}

void trimNewline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

void logTransaction(const struct Account *acc, const char *type, double amount, const char *status) {
    FILE *fp = fopen(STATEMENT_FILE, "a");
    if (fp == NULL) {
        printf("Error: Could not open %s for writing.\n", STATEMENT_FILE);
        return;
    }

    char timestamp[30];
    getTimestamp(timestamp, sizeof(timestamp));

    fprintf(fp, "#%03d | %s | Acc: %d | %-10s | Amount: %8.2f | Balance: %10.2f | %s\n",
            acc->txCount, timestamp, acc->accountNumber, type, amount, acc->balance, status);

    fclose(fp);
}

void deposit(struct Account *acc, double amount) {
    if (amount <= 0) {
        printf("Invalid deposit amount. Please enter a positive value.\n");
        return;
    }

    acc->balance += amount;
    acc->txCount++;
    logTransaction(acc, "DEPOSIT", amount, "SUCCESS");

    printf("Deposit successful! Deposited: %.2f | New Balance: %.2f\n", amount, acc->balance);
}

void withdraw(struct Account *acc, double amount) {
    if (amount <= 0) {
        printf("Invalid withdrawal amount. Please enter a positive value.\n");
        return;
    }

    acc->txCount++;
    if (amount > acc->balance) {
        logTransaction(acc, "WITHDRAW", amount, "FAILED (Insufficient Funds)");
        printf("Transaction failed: Insufficient balance. Current Balance: %.2f\n", acc->balance);
        return;
    }

    acc->balance -= amount;
    logTransaction(acc, "WITHDRAW", amount, "SUCCESS");

    printf("Withdrawal successful! Withdrawn: %.2f | New Balance: %.2f\n", amount, acc->balance);
}

void inquireBalance(struct Account *acc) {
    acc->txCount++;
    logTransaction(acc, "INQUIRY", 0.0, "SUCCESS");

    printf("\n--- Account Details & Balance Inquiry ---\n");
    printf("Account Number : %d\n", acc->accountNumber);
    printf("Account Holder : %s\n", acc->holderName);
    printf("Address        : %s, %s, %s - %s\n",
           acc->address.street, acc->address.city, acc->address.state, acc->address.zip);
    printf("Current Balance: %.2f\n", acc->balance);
    printf("-----------------------------------------\n");
}

void viewStatement() {
    FILE *fp = fopen(STATEMENT_FILE, "r");
    if (fp == NULL) {
        printf("No statement file found yet. Perform a transaction first.\n");
        return;
    }

    char line[256];
    printf("\n--- Transaction Statement (%s) ---\n", STATEMENT_FILE);
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%s", line);
    }
    printf("----------------------------------------------\n");
    fclose(fp);
}

int main() {
    struct Account acc;
    int choice;
    double amount;

    acc.txCount = 0;

    printf("=== Bank Account Record System ===\n");
    printf("Enter Account Number: ");
    while (scanf("%d", &acc.accountNumber) != 1) {
        printf("Invalid account number. Please enter a valid integer: ");
        clearInputBuffer();
    }
    clearInputBuffer();

    printf("Enter Account Holder Name: ");
    fgets(acc.holderName, sizeof(acc.holderName), stdin);
    trimNewline(acc.holderName);

    printf("Enter Street Address: ");
    fgets(acc.address.street, sizeof(acc.address.street), stdin);
    trimNewline(acc.address.street);

    printf("Enter City: ");
    fgets(acc.address.city, sizeof(acc.address.city), stdin);
    trimNewline(acc.address.city);

    printf("Enter State: ");
    fgets(acc.address.state, sizeof(acc.address.state), stdin);
    trimNewline(acc.address.state);

    printf("Enter ZIP/Postal Code: ");
    fgets(acc.address.zip, sizeof(acc.address.zip), stdin);
    trimNewline(acc.address.zip);

    printf("Enter Initial Deposit Balance: ");
    while (scanf("%lf", &acc.balance) != 1) {
        printf("Invalid amount. Please enter a valid number: ");
        clearInputBuffer();
    }
    clearInputBuffer();

    if (acc.balance < 0) {
        printf("Initial balance cannot be negative. Setting to 0.00\n");
        acc.balance = 0.0;
    }

    acc.txCount++;
    logTransaction(&acc, "OPENING", acc.balance, "ACCOUNT CREATED");

    do {
        printf("\n=== Menu ===\n");
        printf("1. Deposit Money\n");
        printf("2. Withdraw Money\n");
        printf("3. Balance Inquiry\n");
        printf("4. View Statement File\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number between 1 and 5.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                printf("Enter amount to deposit: ");
                if (scanf("%lf", &amount) != 1) {
                    printf("Invalid amount. Please enter a valid number.\n");
                    clearInputBuffer();
                    break;
                }
                clearInputBuffer();
                deposit(&acc, amount);
                break;
            case 2:
                printf("Enter amount to withdraw: ");
                if (scanf("%lf", &amount) != 1) {
                    printf("Invalid amount. Please enter a valid number.\n");
                    clearInputBuffer();
                    break;
                }
                clearInputBuffer();
                withdraw(&acc, amount);
                break;
            case 3:
                inquireBalance(&acc);
                break;
            case 4:
                viewStatement();
                break;
            case 5:
                printf("Exiting. All transactions have been saved to %s.\n", STATEMENT_FILE);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}
