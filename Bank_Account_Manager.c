#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct Transaction
{
    char type[30];
    double amount;
    char date[11];
    struct Transaction *next;
} Transaction;

typedef struct
{
    int account_number;
    char *owners_name;
    double balance;
    double unpaid_credit;
    Transaction *history;
    double credit_amount;
    double credit_int_rate;
    int credit_months;
    char creditdate[11];
} Account;
void add_transaction(Account *account, char *type, double amount, char *date) {
    Transaction *transaction = malloc(sizeof(Transaction));
    if (transaction == NULL) {
        printf("NOT ENOUGH MEMORY\n");
        return;
    }
    strcpy(transaction->type, type);
    transaction->amount = amount;
    transaction->next = NULL;
    if (date == NULL) {
        time_t now = time(NULL);
        struct tm *today = localtime(&now);
        strftime(transaction->date, sizeof(transaction->date), "%Y-%m-%d", today);
    } else {
        strcpy(transaction->date, date);
    }
    if (account->history == NULL) {
        account->history = transaction;
    } else {
        Transaction *last = account->history;
        while (last->next != NULL) {
            last = last->next;
        }
        last->next = transaction;
    }
}
void delete_theline(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}
int read_line(char *buffer, int size) {
    if (fgets(buffer, size, stdin) == NULL) {
        return 0;
    }
    int len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
    return 1;
}
int ask_number(char *text, double min, double max, double *result) {
    char buffer[100];
    double number;
    for (int i = 0; i < 3; i++) {
        printf("%s", text);
        if (read_line(buffer, sizeof(buffer)) == 0) {
            return 0;
        }
        if (strlen(buffer) == 0) {
            printf("OPERATION CANCELLED\n");
            return 0;
        }
        if (sscanf(buffer, "%lf", &number) == 1 && number >= min && number <= max) {
            *result = number;
            return 1;
        }
        if (i < 2) {
            printf("ERROR\n");
        }
    }
    printf("TOO MANY INVALID ENTRIES\n");
    return 0;
}
int ask_name(char *buffer, int size) {
    for (int i = 0; i < 3; i++) {
        printf("ENTER THE OWNER'S NAME: ");
        if (read_line(buffer, size) == 0) {
            return 0;
        }
        if (strlen(buffer) == 0) {
            printf("OPERATION CANCELLED\n");
            return 0;
        }
        int valid_name = 1;
        for (int k = 0; buffer[k] != '\0'; k++) {
            char name = buffer[k];
            if (!((name >= 'a' && name <= 'z') || (name >= 'A' && name <= 'Z') || name == ' ')) {
                valid_name = 0;
                break;
            }
        }
        if (valid_name == 1) {
            return 1;
        }
        if (i < 2) {
            printf("ERROR\n");
        }
    }
    printf("TOO MANY INVALID ENTRIES\n");
    return 0;
}
void money_for_deposit(Account *account, double amount) {
    account->balance += amount;
}
double interest_of_credit(double amount, double rate, int months) {
    return (amount * rate * months) / 12 / 100;
}
void credit_information(Account *account, double credit, double interest, double rate, int months) {
    account->balance += credit;
    account->unpaid_credit = credit + interest;
    account->credit_amount = credit;
    account->credit_int_rate = rate;
    account->credit_months = months;
    time_t now = time(NULL);
    struct tm *today = localtime(&now);
    strftime(account->creditdate, sizeof(account->creditdate), "%Y-%m-%d", today);
}
int count_transactions(Transaction *first) {
    int num = 0;
    Transaction *current = first;
    while (current != NULL) {
        num++;
        current = current->next;
    }
    return num;
}
void account_details(Account *account) {
    printf("\nACCOUNT DETAILS\n");
    printf("ACCOUNT NUMBER: %d\n", account->account_number);
    printf("OWNER: %s\n", account->owners_name);
    printf("BALANCE: %.2f HUF\n", account->balance);
    if (account->credit_amount > 0) {
        printf("CREDIT: %.2f HUF AT %.2f%% PER YEAR FOR %d MONTHS, GRANTED ON %s\n", account->credit_amount, account->credit_int_rate, account->credit_months, account->creditdate);
        printf("UNPAID: %.2f HUF OF %.2f HUF\n", account->unpaid_credit, account->credit_amount + interest_of_credit(account->credit_amount, account->credit_int_rate, account->credit_months));
    } else {
        printf("CREDIT: NONE\n");
    }

    printf("TRANSACTIONS: %d\n", count_transactions(account->history));
    Transaction *current = account->history;

    while (current != NULL) {
        printf("%s %s %.2f HUF\n", current->date, current->type, current->amount);
        current = current->next;
    }
}
int find_account(Account *accounts, int search, int count) {
    for (int i = 0; i < count; i++) {
        if (accounts[i].account_number == search) {
            return i;
        }
    }
    return -1;
}
int ask_account(Account *accounts, int count, char *text) {
    double number;
    if (ask_number(text, 10000001, 99999999, &number) == 0) {
        return -1;
    }
    int index = find_account(accounts, (int)number, count);
    if (index == -1) {
        printf("ACCOUNT NOT FOUND\n");
    }
    return index;
}
void deposit_money(Account *accounts, int count) {
    double amount;
    int index = ask_account(accounts, count, "ENTER THE ACCOUNT NUMBER: ");
    if (index == -1) {
        return;
    }
    if (ask_number("AMOUNT OF DEPOSIT IN HUF(0.01-1000000): ", 0.01, 1000000, &amount) == 0) {
        return;
    }
    money_for_deposit(&accounts[index], amount);
    add_transaction(&accounts[index], "DEPOSIT", amount, NULL);
    printf("DEPOSIT %.2f HUF ADDED TO THE ACCOUNT %d. BALANCE: %.2f HUF\n", amount, accounts[index].account_number, accounts[index].balance);
}
void withdraw_money(Account *accounts, int count) {
    double amount;
    int index = ask_account(accounts, count, "ENTER THE ACCOUNT NUMBER: ");
    if (index == -1) {
        return;
    }
    if (ask_number("AMOUNT TO WITHDRAW(0.01-1000000 HUF): ", 0.01, 1000000, &amount) == 0) {
        return;
    }
    if (amount > accounts[index].balance) {
        printf("NOT ENOUGH MONEY. BALANCE: %.2f HUF, REQUESTED: %.2f\n", accounts[index].balance, amount);
        return;
    }
    accounts[index].balance -= amount;
    add_transaction(&accounts[index], "WITHDRAW", amount, NULL);
    printf("WITHDREW %.2f HUF FROM ACCOUNT %d. BALANCE: %.2f HUF\n", amount, accounts[index].account_number, accounts[index].balance);
}
void show_details(Account *accounts, int count) {
    int index = ask_account(accounts, count, "ENTER THE ACCOUNT NUMBER: ");
    if (index == -1) {
        return;
    }
    account_details(&accounts[index]);
}
void list_accounts(Account *accounts, int count) {
    for (int i = 0; i < count; i++) {
        account_details(&accounts[i]);
    }
}
void create_account(Account **accounts, int *count) {
    char buffer[1000];
    if (ask_name(buffer, sizeof(buffer)) == 0) {
    return;
    }
    double deposit;
    if (ask_number("YOUR INITIAL DEPOSIT(HUF) (0.01-1000000): ", 0.01, 1000000, &deposit) == 0) {
        return;
    }
    Account *accounts_bigger = realloc(*accounts, (*count + 1) * sizeof(Account));
    if (accounts_bigger == NULL) {
        printf("NOT ENOUGH MEMORY\n");
        return;
    }
    *accounts = accounts_bigger;
    char *owners_name;
    owners_name = malloc(strlen(buffer) + 1);
    if (owners_name == NULL) {
        printf("NOT ENOUGH MEMORY\n");
        return;
    }
    (*accounts)[*count].owners_name = owners_name;
    strcpy(owners_name, buffer);
    (*accounts)[*count].account_number = 10000001 + *count;
    (*accounts)[*count].balance = deposit;
    (*accounts)[*count].unpaid_credit = 0;
    (*accounts)[*count].credit_amount = 0;
    (*accounts)[*count].credit_int_rate = 0;
    (*accounts)[*count].credit_months = 0;
    strcpy((*accounts)[*count].creditdate, "-");
    (*accounts)[*count].history = NULL;
    add_transaction(&(*accounts)[*count], "DEPOSIT", deposit, NULL);
    printf("ACCOUNT %d CREATED. %s. BALANCE: %.2f HUF\n", (*accounts)[*count].account_number, owners_name, (*accounts)[*count].balance);
    (*count)++;
}
void take_creditt(Account *accounts, int count) {
    double credit, rate, interest, number;
    int months;
    char response[100];
    int index = ask_account(accounts, count, "ENTER THE ACCOUNT NUMBER: ");
    if (index == -1) {
        return;
    }
    if (accounts[index].unpaid_credit > 0) {
        printf("ACCOUNT %d HAS AN UNPAID CREDIT OF %.2f HUF. ONLY ONE CREDIT IS ALLOWED\n", accounts[index].account_number, accounts[index].unpaid_credit);
        return;
    }
    if (ask_number("CREDIT AMOUNT IN HUF(0.01-1000000): ", 0.01, 1000000, &credit) == 0) {
        return;
    }
    if (ask_number("YEARLY INTEREST RATE: ", 0, 100, &rate) == 0) {
        return;
    }
    if (ask_number("AMOUNT OF MONTHS(1-36): ", 1, 36, &number) == 0) {
        return;
    }
    months = (int)number;
    interest = interest_of_credit(credit, rate, months);

    printf("\nYOUR DETAILS\n");
    printf("ACCOUNT NUMBER: %d\n", accounts[index].account_number);
    printf("OWNER: %s\n", accounts[index].owners_name);
    printf("REQUESTED CREDIT AMOUNT: %.2f\n", credit);
    printf("INTEREST: %.2f\n", interest);
    printf("AMOUNT TO PAY: %.2f\n", credit + interest);
    printf("NEW BALANCE: %.2f\n", accounts[index].balance + credit);

    for (int i = 0; i < 3; i++) {
        printf("TAKING THE CREDIT: Y/N: ");
        if (read_line(response, sizeof(response)) == 0) {
            return;
        }
        if (strlen(response) == 0) {
            printf("OPERATION CANCELLED\n");
            return;
        }
        if (strlen(response) == 1 && (response[0] == 'y' || response[0] == 'Y')) {
            printf("SUCCESSFUL\n");
            credit_information(&accounts[index], credit, interest, rate, months);
            add_transaction(&accounts[index], "CREDIT", credit, NULL);
            return;
        }
        if (strlen(response) == 1 && (response[0] == 'n' || response[0] == 'N')) {
            printf("OPERATION CANCELLED\n");
            return;
        }
        if (i < 2) {
            printf("ERROR\n");
        }
    }
    printf("TOO MANY INVALID ENTRIES\n");
}
void pay_credit(Account *accounts, int count) {
    double amount;
    int index = ask_account(accounts, count, "ENTER THE ACCOUNT NUMBER: ");
    if (index == -1) {
        return;
    }
    if (accounts[index].unpaid_credit <= 0) {
        printf("NO UNPAID CREDIT\n");
        return;
    }
    printf("UNPAID CREDIT %.2f HUF\n", accounts[index].unpaid_credit);
    if (ask_number("AMOUNT TO PAY(0.01-1000000 HUF): ", 0.01, 1000000, &amount) == 0) {
        return;
    }
    if (amount > accounts[index].unpaid_credit) {
        printf("AMOUNT IS MORE THAN THE CREDIT\n");
        return;
    }
    if (amount > accounts[index].balance) {
        printf("NOT ENOUGH MONEY. BALANCE: %.2f HUF, REQUESTED: %.2f\n", accounts[index].balance, amount);
        return;
    }
    accounts[index].balance -= amount;
    accounts[index].unpaid_credit -= amount;
    add_transaction(&accounts[index], "PAY CREDIT", amount, NULL);
    printf("PAID %.2f HUF. BALANCE: %.2f HUF\n", amount, accounts[index].balance);
    if (accounts[index].unpaid_credit < 0.01) { 
        accounts[index].unpaid_credit = 0;
        printf("CREDIT IS FULLY PAID\n");
    }
}
void transfer_money(Account *accounts, int count) {
    double amount;
    int from = ask_account(accounts, count, "ENTER THE SOURCE ACCOUNT: ");
    if (from == -1) {
        return;
    }
    int to = ask_account(accounts, count, "ENTER THE DESTINATION ACCOUNT: ");
    if (to == -1) {
        return;
    }
    if (from == to) {
        printf("ERROR\n");
        return;
    }
    if (ask_number("AMOUNT TO TRANSFER(0.01-1000000 HUF): ", 0.01, 1000000, &amount) == 0) {
        return;
    }
    if (amount > accounts[from].balance) {
        printf("NOT ENOUGH MONEY. BALANCE: %.2f HUF, REQUESTED: %.2f\n", accounts[from].balance, amount);
        return;
    }
    accounts[from].balance -= amount;
    accounts[to].balance += amount;
    add_transaction(&accounts[from], "TRANSFER OUT", amount, NULL);
    add_transaction(&accounts[to], "TRANSFER IN", amount, NULL);
    printf("TRANSFERRED %.2f HUF FROM ACCOUNT %d TO %d. BALANCE OF %d: %.2f HUF, BALANCE OF %d: %.2f HUF\n",
           amount, accounts[from].account_number, accounts[to].account_number, accounts[from].account_number, accounts[from].balance, accounts[to].account_number, accounts[to].balance);
}
void data_file(Account *accounts, int count) {
    FILE *fsmthng;
    fsmthng = fopen("bank.dat", "w");
    if (fsmthng == NULL) {
        printf("CANNOT OPEN THE FILE\n");
        return;
    }
    fprintf(fsmthng, "%d\n", count);
    for (int i = 0; i < count; i++) {
        fprintf(fsmthng, "%d, %.2f, %.2f, %s\n", accounts[i].account_number, accounts[i].balance, accounts[i].unpaid_credit, accounts[i].owners_name);
        fprintf(fsmthng, "%.2f, %.2f, %d, %s\n", accounts[i].credit_amount, accounts[i].credit_int_rate, accounts[i].credit_months, accounts[i].creditdate);
        fprintf(fsmthng, "%d\n", count_transactions(accounts[i].history));
        Transaction *current = accounts[i].history;
        while (current != NULL) {
            fprintf(fsmthng, "%s, %.2f, %s\n", current->date, current->amount, current->type);
            current = current->next;
        }
    }
    fclose(fsmthng);
}
void free_bank(Account *accounts, int count) {
    for (int i = 0; i < count; i++) {
        free(accounts[i].owners_name);
        Transaction *current = accounts[i].history;
        while (current != NULL) {
            Transaction *nextt = current->next;
            free(current);
            current = nextt;
        }
    }
    free(accounts);
}
void loading_bank_at_startup(Account **accounts, int *count) {
    FILE *fsmthng;
    fsmthng = fopen("bank.dat", "r");
    if (fsmthng == NULL) {
        printf("NO DATA FILE FOUND. STARTING WITH AN EMPTY BANK\n");
        return;
    }
    int number_ofaccounts;
    if (fscanf(fsmthng, "%d", &number_ofaccounts) != 1) {
        printf("DATA FILE IS DAMAGED\n");
        fclose(fsmthng);
        return;
    }
    if (number_ofaccounts == 0) {
        fclose(fsmthng);
        printf("LOADED 0 ACCOUNTS FROM bank.dat\n");
        return;
    }
    *accounts = malloc(number_ofaccounts * sizeof(Account));
    if (*accounts == NULL) {
        printf("NOT ENOUGH MEMORY\n");
        fclose(fsmthng);
        return;
    }
    char buffer[1000];
    int account_number;
    double balance, credit;
    for (int i = 0; i < number_ofaccounts; i++) {
        if (fscanf(fsmthng, "%d, %lf, %lf, %999[^\n]", &account_number, &balance, &credit, buffer) != 4) {
            free_bank(*accounts, i);
            *accounts = NULL;
            printf("DATA FILE IS DAMAGED\n");
            fclose(fsmthng);
            return;
        }
        char *owners_name;
        owners_name = malloc(strlen(buffer) + 1);
        if (owners_name == NULL) {
            printf("NOT ENOUGH MEMORY\n");
            free_bank(*accounts, i);
            *accounts = NULL;
            fclose(fsmthng);
            return;
        }
        (*accounts)[i].owners_name = owners_name;
        strcpy(owners_name, buffer);
        (*accounts)[i].account_number = account_number;
        (*accounts)[i].balance = balance;
        (*accounts)[i].unpaid_credit = credit;
        (*accounts)[i].history = NULL;
        if (fscanf(fsmthng, "%lf, %lf, %d, %10s", &(*accounts)[i].credit_amount, &(*accounts)[i].credit_int_rate, &(*accounts)[i].credit_months, (*accounts)[i].creditdate) != 4) {
            free_bank(*accounts, i + 1);
            *accounts = NULL;
            printf("DATA FILE IS DAMAGED\n");
            fclose(fsmthng);
            return;
        }
        int number_of_transactions;
        if (fscanf(fsmthng, "%d", &number_of_transactions) != 1) {
            free_bank(*accounts, i + 1);
            *accounts = NULL;
            printf("DATA FILE IS DAMAGED\n");
            fclose(fsmthng);
            return;
        }
        for (int k = 0; k < number_of_transactions; k++) {
            char date[11], type[30];
            double amount;
            if (fscanf(fsmthng, " %10[^,], %lf, %29[^\n]", date, &amount, type) != 3) {
                free_bank(*accounts, i + 1);
                *accounts = NULL;
                printf("DATA FILE IS DAMAGED\n");
                fclose(fsmthng);
                return;
            }
            add_transaction(&(*accounts)[i], type, amount, date);
        }
    }
    fclose(fsmthng);
    *count = number_ofaccounts;
    printf("LOADED %d ACCOUNTS FROM bank.dat\n", number_ofaccounts);
}
int main(void) {

    Account *accounts = NULL;
    int account_count = 0;
    int choice = -1;
    int input;
    loading_bank_at_startup(&accounts, &account_count);

    do {
        printf("\nMAIN MENU:\n");
        printf("1.CREATE ACCOUNT\n");
        printf("2.DEPOSIT\n");
        printf("3.CREDIT\n");
        printf("4.PAY THE CREDIT\n");
        printf("5.WITHDRAW\n");
        printf("6.TRANSFER\n");
        printf("7.ACCOUNT DETAILS\n");
        printf("8.LIST ACCOUNTS\n");
        printf("0.EXIT\n");

        printf("ENTER THE OPERATION: ");
        if (scanf("%d", &input) != 1) {
            delete_theline();
            printf("INVALID OPERATION\n");
            continue;
        }
        delete_theline();

        if ((input >= 2 && input <= 8) && account_count == 0) {
            printf("THERE ARE NO ACCOUNTS. CREATE ONE FIRST\n");
            continue;
        }

        choice = input;
        switch (choice)
        {
        case 1:
            create_account(&accounts, &account_count);
            break;
        case 2:
            deposit_money(accounts, account_count);
            break;
        case 3:
            take_creditt(accounts, account_count);
            break;
        case 4:
            pay_credit(accounts, account_count);
            break;
        case 5:
            withdraw_money(accounts, account_count);
            break;
        case 6:
            transfer_money(accounts, account_count);
            break;
        case 7:
            show_details(accounts, account_count);
            break;
        case 8:
            list_accounts(accounts, account_count);
            break;
        case 0:
            break;
        default:
            printf("INVALID OPERATION\n");
            break;
        }
        if (choice >= 1 && choice <= 6) {
            data_file(accounts, account_count);
        }
    } while (choice != 0);
    free_bank(accounts, account_count);
    return 0;
}
