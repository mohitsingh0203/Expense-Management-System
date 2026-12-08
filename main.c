/*
 * Project  : Expense Management System
 * Author   : Mohit Singh
 * Language : C
 * About    : A simple menu-driven program to record and manage
 *            daily expenses. Data is saved in a text file so it
 *            is not lost when the program is closed.
 */

#include <stdio.h>
#include <stdlib.h>   // for exit()
#include <string.h>   // for strlen(), strcmp(), strcpy()

#define MAX_EXPENSES 100          // maximum number of expenses we can store
#define FILE_NAME "expenses.txt"  // file where expenses are saved

/* ---------- Structure to store ONE expense ---------- */
struct Expense {
    int id;               // unique number of the expense
    int day;
    int month;
    int year;
    char category[30];    // e.g. Food, Travel (one word)
    float amount;         // money spent
    char description[50]; // small note about the expense
};

/* ---------- Global variables ---------- */
struct Expense expenses[MAX_EXPENSES];  // array of all expenses
int count = 0;                          // how many expenses are stored now


/* =====================================================
 * Function: clearInputBuffer
 * Removes leftover characters (like the Enter key) from
 * the keyboard buffer so the next input works properly.
 * ===================================================== */
void clearInputBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        // do nothing, just throw away the characters
    }
}


/* =====================================================
 * Function: getIntInput
 * Asks the user for a whole number between min and max.
 * Keeps asking until the user enters a valid number.
 * ===================================================== */
int getIntInput(const char prompt[], int min, int max) {
    int value;
    int result;

    while (1) {
        printf("%s", prompt);
        result = scanf("%d", &value);

        if (result == EOF) {      // input closed (Ctrl+Z), so stop program
            exit(0);
        }

        if (result == 1 && value >= min && value <= max) {
            clearInputBuffer();
            return value;         // valid number, give it back
        }

        printf("Invalid input! Enter a number between %d and %d.\n", min, max);
        clearInputBuffer();
    }
}


/* =====================================================
 * Function: getAmountInput
 * Asks the user for the amount of money.
 * The amount must be greater than 0.
 * ===================================================== */
float getAmountInput() {
    float value;
    int result;

    while (1) {
        printf("Enter amount (Rs.): ");
        result = scanf("%f", &value);

        if (result == EOF) {
            exit(0);
        }

        if (result == 1 && value > 0 && value <= 10000000) {
            clearInputBuffer();
            return value;
        }

        printf("Invalid amount! Enter a positive number.\n");
        clearInputBuffer();
    }
}


/* =====================================================
 * Function: daysInMonth
 * Tells how many days a month has (checks leap year too).
 * Used to validate the date entered by the user.
 * ===================================================== */
int daysInMonth(int month, int year) {
    if (month == 2) {
        // leap year rule
        if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
            return 29;
        }
        return 28;
    } else if (month == 4 || month == 6 || month == 9 || month == 11) {
        return 30;
    }
    return 31;
}


/* =====================================================
 * Function: toLowerText
 * Copies text from 'source' to 'dest' after changing all
 * capital letters to small letters. Helps in searching
 * without worrying about capital/small letters.
 * ===================================================== */
void toLowerText(const char source[], char dest[]) {
    int i;
    for (i = 0; source[i] != '\0'; i++) {
        if (source[i] >= 'A' && source[i] <= 'Z') {
            dest[i] = source[i] + 32;   // convert to small letter
        } else {
            dest[i] = source[i];
        }
    }
    dest[i] = '\0';   // end of string
}


/* =====================================================
 * Function: loadExpenses
 * Reads all saved expenses from the file into the array.
 * If the file does not exist (first run), nothing happens.
 * ===================================================== */
void loadExpenses() {
    FILE *fp = fopen(FILE_NAME, "r");

    if (fp == NULL) {
        return;   // no file yet, so start with an empty list
    }

    // read one record at a time; fscanf returns 7 when all 7 values are read
    while (count < MAX_EXPENSES &&
           fscanf(fp, "%d %d %d %d %29s %f %49[^\n]",
                  &expenses[count].id,
                  &expenses[count].day,
                  &expenses[count].month,
                  &expenses[count].year,
                  expenses[count].category,
                  &expenses[count].amount,
                  expenses[count].description) == 7) {
        count++;
    }

    fclose(fp);
}


/* =====================================================
 * Function: saveExpenses
 * Writes all expenses from the array into the file.
 * The old file content is replaced with the new data.
 * ===================================================== */
void saveExpenses() {
    FILE *fp = fopen(FILE_NAME, "w");
    int i;

    if (fp == NULL) {
        printf("Error: could not save data to file!\n");
        return;
    }

    for (i = 0; i < count; i++) {
        fprintf(fp, "%d %d %d %d %s %.2f %s\n",
                expenses[i].id,
                expenses[i].day,
                expenses[i].month,
                expenses[i].year,
                expenses[i].category,
                expenses[i].amount,
                expenses[i].description);
    }

    fclose(fp);
}


/* =====================================================
 * Function: addExpense
 * Takes details of a new expense from the user, stores
 * it in the array and saves it to the file.
 * ===================================================== */
void addExpense() {
    struct Expense e;   // temporary variable to hold the new expense
    int len;

    if (count >= MAX_EXPENSES) {
        printf("\nExpense list is full! Delete some expenses first.\n");
        return;
    }

    printf("\n--- Add New Expense ---\n");

    // give the new expense an ID (one more than the last one)
    if (count == 0) {
        e.id = 1;
    } else {
        e.id = expenses[count - 1].id + 1;
    }

    // date input with validation
    e.year  = getIntInput("Enter year (e.g. 2026): ", 2000, 2100);
    e.month = getIntInput("Enter month (1-12): ", 1, 12);
    e.day   = getIntInput("Enter day: ", 1, daysInMonth(e.month, e.year));

    // category input (only one word allowed)
    printf("Enter category (one word, e.g. Food): ");
    while (scanf("%29s", e.category) != 1) {
        printf("Invalid category! Try again: ");
        clearInputBuffer();
    }
    clearInputBuffer();

    // amount input
    e.amount = getAmountInput();

    // description input (can have spaces, so we use fgets)
    printf("Enter description: ");
    fgets(e.description, sizeof(e.description), stdin);

    len = strlen(e.description);
    if (len > 0 && e.description[len - 1] == '\n') {
        e.description[len - 1] = '\0';   // remove the Enter key from the text
    } else {
        clearInputBuffer();              // text was too long, remove the extra part
    }

    if (strlen(e.description) == 0) {
        strcpy(e.description, "None");   // file needs some text here
    }

    // store in array and save to file
    expenses[count] = e;
    count++;
    saveExpenses();

    printf("\nExpense added successfully! (ID = %d)\n", e.id);
}


/* =====================================================
 * Function: printHeading
 * Prints the table heading. Used by display and search.
 * ===================================================== */
void printHeading() {
    printf("\n%-4s %-10s  %-15s %-25s %10s\n",
           "ID", "Date", "Category", "Description", "Amount");
    printf("------------------------------------------------------------------\n");
}


/* =====================================================
 * Function: printExpense
 * Prints one expense as a row of the table.
 * ===================================================== */
void printExpense(struct Expense e) {
    printf("%-4d %02d-%02d-%04d  %-15s %-25s %10.2f\n",
           e.id, e.day, e.month, e.year,
           e.category, e.description, e.amount);
}


/* =====================================================
 * Function: displayExpenses
 * Shows all the recorded expenses in a table.
 * ===================================================== */
void displayExpenses() {
    int i;

    printf("\n--- All Expenses ---\n");

    if (count == 0) {
        printf("No expenses recorded yet.\n");
        return;
    }

    printHeading();
    for (i = 0; i < count; i++) {
        printExpense(expenses[i]);
    }
}


/* =====================================================
 * Function: calculateTotal
 * Adds the amount of every expense and shows the total.
 * ===================================================== */
void calculateTotal() {
    float total = 0;
    int i;

    printf("\n--- Total Expenses ---\n");

    for (i = 0; i < count; i++) {
        total = total + expenses[i].amount;
    }

    printf("Number of expenses : %d\n", count);
    printf("Total amount spent : Rs. %.2f\n", total);
}


/* =====================================================
 * Function: searchByCategory
 * Asks for a category name and shows all expenses that
 * belong to it (capital/small letters do not matter).
 * ===================================================== */
void searchByCategory() {
    char searchName[30];
    char searchLower[30];
    char currentLower[30];
    int i;
    int found = 0;        // counts how many matches we find
    float total = 0;

    printf("\n--- Search by Category ---\n");

    if (count == 0) {
        printf("No expenses recorded yet.\n");
        return;
    }

    printf("Enter category to search: ");
    while (scanf("%29s", searchName) != 1) {
        printf("Invalid input! Try again: ");
        clearInputBuffer();
    }
    clearInputBuffer();

    toLowerText(searchName, searchLower);

    for (i = 0; i < count; i++) {
        toLowerText(expenses[i].category, currentLower);

        if (strcmp(searchLower, currentLower) == 0) {   // 0 means both are same
            if (found == 0) {
                printHeading();   // print heading only before the first match
            }
            printExpense(expenses[i]);
            total = total + expenses[i].amount;
            found++;
        }
    }

    if (found == 0) {
        printf("No expenses found in category '%s'.\n", searchName);
    } else {
        printf("\nExpenses found : %d\n", found);
        printf("Category total : Rs. %.2f\n", total);
    }
}


/* =====================================================
 * Function: deleteExpense
 * Deletes one expense using its ID. The remaining expenses
 * are shifted up to fill the empty place in the array.
 * ===================================================== */
void deleteExpense() {
    int id;
    int i;
    int position = -1;   // -1 means "not found yet"
    char choice;

    printf("\n--- Delete Expense ---\n");

    if (count == 0) {
        printf("No expenses to delete.\n");
        return;
    }

    displayExpenses();

    id = getIntInput("\nEnter the ID of the expense to delete: ", 1, 100000);

    // find the position of this ID in the array
    for (i = 0; i < count; i++) {
        if (expenses[i].id == id) {
            position = i;
            break;
        }
    }

    if (position == -1) {
        printf("No expense found with ID %d.\n", id);
        return;
    }

    // ask for confirmation before deleting
    printf("Are you sure you want to delete this expense? (y/n): ");
    scanf(" %c", &choice);
    clearInputBuffer();

    if (choice == 'y' || choice == 'Y') {
        // move every expense after 'position' one step back
        for (i = position; i < count - 1; i++) {
            expenses[i] = expenses[i + 1];
        }
        count--;
        saveExpenses();
        printf("Expense deleted successfully!\n");
    } else {
        printf("Delete cancelled.\n");
    }
}


/* =====================================================
 * Function: monthlySummary
 * Asks for a month and year, then shows how many expenses
 * were made in that month and the total amount spent.
 * ===================================================== */
void monthlySummary() {
    int month, year;
    int i;
    int found = 0;
    float total = 0;

    printf("\n--- Monthly Expense Summary ---\n");

    month = getIntInput("Enter month (1-12): ", 1, 12);
    year  = getIntInput("Enter year (e.g. 2026): ", 2000, 2100);

    for (i = 0; i < count; i++) {
        if (expenses[i].month == month && expenses[i].year == year) {
            if (found == 0) {
                printHeading();
            }
            printExpense(expenses[i]);
            total = total + expenses[i].amount;
            found++;
        }
    }

    if (found == 0) {
        printf("No expenses found for %02d-%04d.\n", month, year);
    } else {
        printf("\nSummary for %02d-%04d\n", month, year);
        printf("Number of expenses : %d\n", found);
        printf("Total spent        : Rs. %.2f\n", total);
        printf("Average per expense: Rs. %.2f\n", total / found);
    }
}


/* =====================================================
 * Function: showMenu
 * Prints the main menu on the screen.
 * ===================================================== */
void showMenu() {
    printf("\n==========================================\n");
    printf("        EXPENSE MANAGEMENT SYSTEM\n");
    printf("==========================================\n");
    printf("1. Add New Expense\n");
    printf("2. Display All Expenses\n");
    printf("3. Calculate Total Expenses\n");
    printf("4. Search Expenses by Category\n");
    printf("5. Delete an Expense\n");
    printf("6. Monthly Expense Summary\n");
    printf("7. Exit\n");
    printf("------------------------------------------\n");
}


/* =====================================================
 * Function: main
 * Starting point of the program. Loads the saved data and
 * keeps showing the menu until the user chooses Exit.
 * ===================================================== */
int main() {
    int choice;

    loadExpenses();   // read old data from the file

    printf("Welcome to the Expense Management System!\n");
    printf("%d expense(s) loaded from file.\n", count);

    do {
        showMenu();
        choice = getIntInput("Enter your choice (1-7): ", 1, 7);

        switch (choice) {
            case 1:
                addExpense();
                break;
            case 2:
                displayExpenses();
                break;
            case 3:
                calculateTotal();
                break;
            case 4:
                searchByCategory();
                break;
            case 5:
                deleteExpense();
                break;
            case 6:
                monthlySummary();
                break;
            case 7:
                printf("\nThank you for using the program. Goodbye!\n");
                break;
        }
    } while (choice != 7);

    return 0;
}
