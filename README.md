# ATM Banking Management System

A menu-driven ATM and account management program written in C. It uses structures, pointers, dynamic memory allocation, functions, loops, and conditional statements.

## Features

- Create accounts with unique account numbers
- Display all created accounts
- Search for an account
- Update account name and PIN
- Delete an account
- Login using account number and PIN
- Check account balance
- Deposit and withdraw money
- Validate PIN length and transaction amounts

## Project files

| File | Description |
|---|---|
| `bank.c` | Main program and banking operations |
| `header.h` | Standard library includes and header guard |

## Requirements

- GCC compiler
- Linux, macOS, or another C development environment

## Compile

```bash
gcc bank.c -o atm
```

## Run

Pass the maximum number of accounts as a command-line argument:

```bash
./atm 5
```

This example allocates space for up to five accounts.

## Important notes

- Account data is stored only in dynamically allocated memory and is lost when the program exits. File/database persistence is not implemented.
- This is an educational project, not production banking software.
- PINs are stored and displayed in plain text in this demonstration. Do not use real credentials or financial data.

## Concepts demonstrated

C structures, typedef, pointers, pointer-to-pointer, dynamic memory allocation (`malloc`/`free`), functions, arrays, searching, and menu-driven programming.
