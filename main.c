#define _CRT_SECURE_NO_WARNINGS
/*
 * Personal Budget Tracker
 * Features: add income/expense (with category menu), view all,
 *           summary by category, delete a record, save/load from file.
 * Concepts: struct, array, array of strings, functions, loops, switch,
 *           file I/O, input validation.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define FILE_NAME   "budget.txt"

typedef struct {
    int    type;          /* 1 = income, 2 = expense */
    char   category[30];  /* chosen from the category menu */
    double amount;
} Record;

Record records[MAX_RECORDS];
int count = 0;

/* fixed category lists */
const char* expenseCats[] = { "Rent", "Food", "Transport", "Entertainment","Tuition", "Healthcare", "Other" };
const char* incomeCats[] = { "Salary", "Allowance", "Scholarship", "Gift", "Other" };

/* ---------- input helpers ---------- */
void clearInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int readInt(const char* prompt, int min, int max) {
    int v, r;
    while (1) {
        printf("%s", prompt);
        r = scanf("%d", &v);
        if (r == EOF) exit(0);
        clearInput();
        if (r == 1 && v >= min && v <= max) return v;
        printf("Invalid input. Enter a number from %d to %d.\n", min, max);
    }
}

double readAmount(const char* prompt) {
    double v;
    int r;
    while (1) {
        printf("%s", prompt);
        r = scanf("%lf", &v);
        if (r == EOF) exit(0);
        clearInput();
        if (r == 1 && v > 0) return v;
        printf("Invalid amount. Enter a number greater than 0.\n");
    }
}

/* shows the category list for income or expense and copies the choice */
void chooseCategory(int type, char* dest) {
    const char** list = (type == 1) ? incomeCats : expenseCats;
    int n = (type == 1) ? (int)(sizeof(incomeCats) / sizeof(incomeCats[0]))
        : (int)(sizeof(expenseCats) / sizeof(expenseCats[0]));
    printf("Choose category:\n");
    for (int i = 0; i < n; i++)
        printf("%d. %s\n", i + 1, list[i]);
    int choice = readInt("Choice: ", 1, n);
    strcpy(dest, list[choice - 1]);
}

/* ---------- features ---------- */
void addRecord(int type) {
    if (count >= MAX_RECORDS) {
        printf("Storage full (%d records).\n", MAX_RECORDS);
        return;
    }
    Record* r = &records[count];
    r->type = type;
    chooseCategory(type, r->category);
    r->amount = readAmount("Amount: ");
    count++;
    printf("%s added.\n", type == 1 ? "Income" : "Expense");
}

void viewRecords(void) {
    if (count == 0) {
        printf("No records yet.\n");
        return;
    }
    printf("\n%-4s %-9s %-15s %10s\n", "No.", "Type", "Category", "Amount");
    printf("--------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-4d %-9s %-15s %10.2f\n", i + 1,
            records[i].type == 1 ? "Income" : "Expense",
            records[i].category, records[i].amount);
    }
}

void showSummary(void) {
    double income = 0, expense = 0;
    for (int i = 0; i < count; i++) {
        if (records[i].type == 1) income += records[i].amount;
        else expense += records[i].amount;
    }
    printf("\n===== Summary =====\n");
    printf("Total income : %.2f\n", income);
    printf("Total expense: %.2f\n", expense);
    printf("Balance      : %.2f\n", income - expense);
    if (income - expense < 0) printf("Warning: you are overspending!\n");

    printf("\nExpenses by category:\n");
    for (int i = 0; i < count; i++) {
        if (records[i].type != 2) continue;
        int seen = 0;                       /* skip if category already counted */
        for (int j = 0; j < i; j++)
            if (records[j].type == 2 &&
                strcmp(records[j].category, records[i].category) == 0) {
                seen = 1;
                break;
            }
        if (seen) continue;
        double sum = 0;
        for (int j = i; j < count; j++)
            if (records[j].type == 2 &&
                strcmp(records[j].category, records[i].category) == 0)
                sum += records[j].amount;
        printf("  %-15s %10.2f (%.1f%%)\n", records[i].category, sum,
            expense > 0 ? sum / expense * 100 : 0);
    }
}

void deleteRecord(void) {
    if (count == 0) {
        printf("Nothing to delete.\n");
        return;
    }
    viewRecords();
    int n = readInt("Record number to delete (0 to cancel): ", 0, count);
    if (n == 0) return;
    for (int i = n - 1; i < count - 1; i++) records[i] = records[i + 1];
    count--;
    printf("Record deleted.\n");
}

/* ---------- file I/O ---------- */
void saveRecords(void) {
    FILE* fp = fopen(FILE_NAME, "w");
    if (!fp) {
        printf("Could not save file.\n");
        return;
    }
    for (int i = 0; i < count; i++)
        fprintf(fp, "%d %s %.2f\n", records[i].type, records[i].category,
            records[i].amount);
    fclose(fp);
    printf("Saved %d records to %s.\n", count, FILE_NAME);
}

void loadRecords(void) {
    FILE* fp = fopen(FILE_NAME, "r");
    if (!fp) return;                        /* first run: no file yet */
    while (count < MAX_RECORDS &&
        fscanf(fp, "%d %29s %lf", &records[count].type,
            records[count].category, &records[count].amount) == 3)
        count++;
    fclose(fp);
    printf("Loaded %d records.\n", count);
}

/* ---------- main menu ---------- */
int main(void) {
    int choice;
    loadRecords();
    do {
        printf("\n===== Personal Budget Tracker =====\n");
        printf("1. Add income\n2. Add expense\n3. View all records\n");
        printf("4. Summary\n5. Delete a record\n6. Save and exit\n");
        choice = readInt("Choose: ", 1, 6);
        switch (choice) {
        case 1: addRecord(1);   break;
        case 2: addRecord(2);   break;
        case 3: viewRecords();  break;
        case 4: showSummary();  break;
        case 5: deleteRecord(); break;
        case 6: saveRecords();  break;
        }
    } while (choice != 6);
    return 0;
}