# Expense Management System

**Student Name:** Mohit Singh

## Project Description

The Expense Management System is a simple console-based program written in C.
It helps a user record daily expenses, view them, search them by category,
delete them, and see a monthly summary. All data is saved in a text file
(`expenses.txt`), so the records are still there the next time the program runs.

This is a 1st-year B.Tech CSE beginner project, made to practise the basics of C.

## Features

- Add a new expense (date, category, amount, description)
- Display all recorded expenses in a table
- Calculate the total of all expenses
- Search expenses by category (capital/small letters do not matter)
- Delete an expense using its ID
- Simple monthly expense summary (count, total and average)
- Data is saved and loaded automatically using file handling
- Menu-driven interface with input validation (date, amount, menu choice)

## Technologies Used

- Language: C
- Compiler: GCC (MinGW on Windows)
- Editor: Visual Studio Code
- Version control: Git and GitHub

## Concepts Learned

- Variables and data types
- if-else statements
- switch statements
- Loops (while, do-while, for)
- Functions
- Arrays
- Structures (`struct`)
- File handling (`fopen`, `fprintf`, `fscanf`, `fclose`)
- Input validation

## How to Compile and Run

1. Install a C compiler (GCC / MinGW) and make sure `gcc` works in the terminal:
   ```
   gcc --version
   ```
2. Open the project folder in VS Code and open the terminal (`Ctrl + ~`).
3. Compile:
   ```
   gcc main.c -o expense
   ```
4. Run (Windows):
   ```
   .\expense.exe
   ```

## Sample Output

```
Welcome to the Expense Management System!
2 expense(s) loaded from file.

==========================================
        EXPENSE MANAGEMENT SYSTEM
==========================================
1. Add New Expense
2. Display All Expenses
3. Calculate Total Expenses
4. Search Expenses by Category
5. Delete an Expense
6. Monthly Expense Summary
7. Exit
------------------------------------------
Enter your choice (1-7): 2

--- All Expenses ---

ID   Date        Category        Description                   Amount
------------------------------------------------------------------
1    05-11-2026  Food            Lunch with friends            250.50
2    07-11-2026  Travel          Bus pass                      100.00

Enter your choice (1-7): 3

--- Total Expenses ---
Number of expenses : 2
Total amount spent : Rs. 350.50

Enter your choice (1-7): 6

--- Monthly Expense Summary ---
Enter month (1-12): 11
Enter year (e.g. 2026): 2026

Summary for 11-2026
Number of expenses : 2
Total spent        : Rs. 350.50
Average per expense: Rs. 175.25
```

## Note

- Category must be one word (for example `Food`, `Travel`, `Books`).
- Up to 100 expenses can be stored.

## Future Improvements

- Edit an existing expense
- Sort expenses by date or amount
- Yearly report
