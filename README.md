# Fruit Sales Management System

![C](https://img.shields.io/badge/Language-C-blue)
![GCC](https://img.shields.io/badge/Compiler-GCC-green)
![Platform](https://img.shields.io/badge/Platform-Windows-lightgrey)
![License](https://img.shields.io/badge/Status-Academic_Project-orange)

A console-based sales management and reporting system for a small fruit shop.
The program supports role-based staff access, checkout operations, persistent
sales records, and sales reports.

## Features

### Store Manager
- Register assistant store managers
- View weekly sales summaries
- View monthly sales summaries
- View highest-selling products

### Assistant Store Manager
- Register cashiers
- View daily sales summaries
- View transactions by cashier counter

### Cashier
- Enter product codes and quantities
- Merge repeated products in one checkout
- Display and save transaction receipts
- Use a unique cashier counter

## System Overview

![System overview](assets/system-overview.svg)

## Project Structure

```text
Fruit-Sales-Management/
|-- main.c
|-- .gitignore
|-- README.md
|-- receipts/
|-- assets/
```

Runtime files are created automatically:

```text
products.dat
assistants.dat
cashiers.dat
sales.txt
```

## Requirements

- Windows
- GCC compiler
- Optional: Visual Studio Code with the C/C++ extension

## Build and Run

### From Command Prompt

1. Open Command Prompt.
2. Change to the project folder, where it is installed. For example:

   ```cmd
   cd /d C:\CODES\ProgramingCAssignment
   ```

3. Compile the program (GCC must be installed and available on `PATH`):

   ```cmd
   gcc main.c -o main.exe
   ```

4. Run it:

   ```cmd
   main.exe
   ```

On the first run, the program creates `products.dat`. Keep the `receipts`
folder next to `main.exe`; the program saves customer receipts there.

### From VS Code

1. Open the project folder in VS Code.
2. Press `Ctrl+Shift+B` to build the program.
3. Open a terminal in the project folder and run:

   ```cmd
   main.exe
   ```

The VS Code build task expects GCC at `C:\MinGW\bin\gcc.exe`. If GCC is
installed elsewhere, update the compiler path in `.vscode/tasks.json`.

## Default Manager Login

```text
ID:       manager
Password: admin123
```

## Example Workflow

1. Log in as the store manager.
2. Register an assistant store manager.
3. Log in as the assistant.
4. Register a cashier and assign a counter.
5. Log in as the cashier.
6. Enter product codes and quantities.
7. Confirm the sale.

The receipt is printed to the console and saved in the `receipts` folder.

## Product Data

| Code | Product | Price (RM) |
|---|---|---:|
| F001 | Apple | 1.50 |
| F002 | Banana | 0.80 |
| F003 | Orange | 1.20 |
| F004 | Mango | 3.00 |
| F005 | Watermelon | 8.50 |
| F006 | Grapes (500g) | 9.90 |

## Persistence

The program stores binary staff and product records with `fwrite()` and
`fread()`. Sales records and generated receipts are stored as text files.
All generated data remains available after the program is closed.

## Course Coverage

This project uses beginner-level C concepts covered by the lecture slides:

- Selection and repetition structures
- One-dimensional arrays
- Character arrays and strings
- Structures and pointers
- Functions and arrays passed to functions
- Standard file input and output

The project does not require dynamic memory allocation or low-level UNIX
system calls.
