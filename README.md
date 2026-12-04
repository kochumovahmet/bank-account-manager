# Bank Account Manager (C)

A command-line bank account manager written in C. It keeps any number of customer accounts in memory, handles deposits, withdrawals, transfers and credits, records every transaction with its date, and saves everything to a text file so the data survives between runs.

## Features

- **Create accounts.** 8-digit account numbers are assigned automatically, starting at `10000001`.
- **Deposit, withdraw and transfer** money between accounts (in HUF). The program checks the balance first.
- **Credits** at a yearly interest rate for 1–36 months. Each account can have only one unpaid credit. Interest = `amount × rate × months / 12 / 100`.
- **Pay back credits** in parts.
- **Transaction history** for each account, listed from oldest to newest with dates.
- **Account details** and a **list of all accounts**.
- **Persistent storage.** `bank.dat` is loaded at startup and rewritten after every change.
- **Robust input.** An empty line cancels the current operation, and each prompt allows 3 invalid entries.

## How it works

| Part | Implementation |
|---|---|
| Accounts | Dynamic array of `Account` structs, grown with `realloc` |
| Owner names | `char *` allocated to the exact length of the name |
| Transaction history | Singly linked list per account (`Transaction *next`) |
| Storage | Plain text file `bank.dat` |
| Memory | Everything is freed on exit (`free_bank`) |

## Build and run

```bash
gcc -std=c99 -Wall -Wextra -o Bank_Account_Manager Bank_Account_Manager.c
cp bank_sample.dat bank.dat   # optional: start with example accounts
./Bank_Account_Manager
```

If there is no `bank.dat`, the program starts with an empty bank and creates the file when the first account is opened.

## Menu

```
1.CREATE ACCOUNT
2.DEPOSIT
3.CREDIT
4.PAY THE CREDIT
5.WITHDRAW
6.TRANSFER
7.ACCOUNT DETAILS
8.LIST ACCOUNTS
0.EXIT
```

## Data file format (`bank.dat`)

```
<number of accounts>
<account number>, <balance>, <unpaid credit>, <owner name>
<credit amount>, <yearly rate %>, <months>, <credit date or ->
<number of transactions>
<date>, <amount>, <type>        (one line per transaction)
```

See `bank_sample.dat` for an example with three accounts.

## What I learned

- Managing dynamic memory in C (`malloc`, `realloc`, `free`) without leaks
- Building and walking linked lists
- Reading and writing a structured text file safely
- Validating user input and handling edge cases

## Author

Ahmet Kochumov, Electrical Engineering student  
[GitHub](https://github.com/kochumovahmet) · [LinkedIn](https://www.linkedin.com/in/ahmet-kochumov-9a312b375)
