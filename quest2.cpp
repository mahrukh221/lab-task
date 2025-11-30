#include <stdio.h>
#include <string.h>

struct Transaction {
    char type[20];
    char date[20];
    float amount;
};

struct Account {
    int accNo;
    char name[50];
    char type[20];
    float balance;
    float interestRate;
    float minBalance;
    char creationDate[20];
    char lastTransactionDate[20];
    struct Transaction history[100];
    int historyCount;
};

int main() {
    struct Account a;
    int choice;

    printf("Enter Account Number: ");
    scanf("%d", &a.accNo);
    printf("Enter Name: ");
    scanf("%s", a.name);
    printf("Enter Account Type (Savings/Current/Fixed): ");
    scanf("%s", a.type);
    printf("Enter Creation Date: ");
    scanf("%s", a.creationDate);

    a.historyCount = 0;

    if(strcmp(a.type, "Savings") == 0) {
        a.minBalance = 1000;
        a.interestRate = 4;
    } else if(strcmp(a.type, "Current") == 0) {
        a.minBalance = 5000;
        a.interestRate = 0;
    } else {
        a.minBalance = 10000;
        a.interestRate = 7;
    }

    printf("Enter Initial Balance: ");
    scanf("%f", &a.balance);

    while(1) {
        printf("\n1. Deposit\n2. Withdraw\n3. Show Details\n4. Show Transaction History\n5. Exit\n");
        scanf("%d", &choice);

        if(choice == 1) {
            struct Transaction t;
            printf("Enter Deposit Amount: ");
            scanf("%f", &t.amount);
            printf("Enter Date: ");
            scanf("%s", t.date);
            strcpy(t.type, "Deposit");
            a.balance += t.amount;
            strcpy(a.lastTransactionDate, t.date);
            a.history[a.historyCount++] = t;
        }

        else if(choice == 2) {
            struct Transaction t;
            printf("Enter Withdrawal Amount: ");
            scanf("%f", &t.amount);
            if(a.balance - t.amount < a.minBalance) {
                printf("Insufficient balance\n");
                continue;
            }
            printf("Enter Date: ");
            scanf("%s", t.date);
            strcpy(t.type, "Withdrawal");
            a.balance -= t.amount;
            strcpy(a.lastTransactionDate, t.date);
            a.history[a.historyCount++] = t;
        }

        else if(choice == 3) {
            printf("\nAccount No: %d\nName: %s\nType: %s\nBalance: %.2f\nInterest Rate: %.2f%%\nMinimum Balance: %.2f\nCreated On: %s\nLast Transaction Date: %s\n",
                   a.accNo, a.name, a.type, a.balance, a.interestRate, a.minBalance, a.creationDate, a.lastTransactionDate);
        }

        else if(choice == 4) {
            for(int i = 0; i < a.historyCount; i++) {
                printf("%s | %.2f | %s\n", a.history[i].type, a.history[i].amount, a.history[i].date);
            }
        }

        else if(choice == 5) break;
    }

    return 0;
}

