/*
 * ============================================================
 *  STUDENT RECORD MANAGEMENT SYSTEM
 *  Data Structure: Array
 *  Operations: Insert, Delete, Update, Display (Menu Driven)
 *  Includes: Login Page
 * ============================================================
 */
 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
 
/* ─────────────── CONSTANTS ─────────────── */
#define MAX      100
#define USERNAME "admin"
#define PASSWORD "admin123"
 
/* ─────────────── STUDENT STRUCTURE ─────────────── */
typedef struct {
    int    id;
    char   name[50];
    int    age;
    float  marks;
    char   branch[30];
} Student;
 
/* ─────────────── GLOBAL ARRAY & COUNT ─────────────── */
Student records[MAX];
int count = 0;
 
/* ═══════════════════════════════════════════════════
 *                  UTILITY HELPERS
 * ═══════════════════════════════════════════════════ */
 
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
 
void printLine(char ch, int n) {
    for (int i = 0; i < n; i++) putchar(ch);
    putchar('\n');
}
 
void printHeader(const char *title) {
    printf("\n");
    printLine('=', 55);
    printf("   %s\n", title);
    printLine('=', 55);
}
 
void pause() {
    printf("\n  Press Enter to continue...");
    clearInputBuffer();
    getchar();
}
 
void readStudent(Student *s) {
    printf("  Enter Student ID   : ");
    scanf("%d", &s->id);
    clearInputBuffer();
    printf("  Enter Name         : ");
    fgets(s->name, sizeof(s->name), stdin);
    s->name[strcspn(s->name, "\n")] = '\0';
    printf("  Enter Age          : ");
    scanf("%d", &s->age);
    printf("  Enter Marks (0-100): ");
    scanf("%f", &s->marks);
    clearInputBuffer();
    printf("  Enter Branch       : ");
    fgets(s->branch, sizeof(s->branch), stdin);
    s->branch[strcspn(s->branch, "\n")] = '\0';
}
 
void printStudentRow(int idx, Student s) {
    printf("  [%2d] ID:%-5d  %-20s  Age:%-3d  Marks:%-6.2f  Branch:%s\n",
           idx + 1, s.id, s.name, s.age, s.marks, s.branch);
}
 
/* ═══════════════════════════════════════════════════
 *                  LOGIN MODULE
 * ═══════════════════════════════════════════════════ */
 
int login() {
    char user[30], pass[30];
    int attempts = 3;
 
    printHeader("STUDENT RECORD MANAGEMENT SYSTEM");
    printf("         Powered by Array Data Structure\n");
    printLine('-', 55);
 
    while (attempts--) {
        printf("\n  Username : ");
        scanf("%s", user);
        printf("  Password : ");
        scanf("%s", pass);
        clearInputBuffer();
 
        if (strcmp(user, USERNAME) == 0 && strcmp(pass, PASSWORD) == 0) {
            printf("\n  ✔  Login Successful! Welcome, %s.\n", user);
            pause();
            return 1;
        }
        printf("\n  ✘  Invalid credentials. Attempts left: %d\n", attempts);
    }
    printf("\n  Account locked. Exiting...\n");
    return 0;
}
 
/* ═══════════════════════════════════════════════════
 *               INSERT OPERATIONS
 * ═══════════════════════════════════════════════════ */
 
/* 1. Insert at Beginning */
void insertAtBeginning() {
    printHeader("INSERT AT BEGINNING");
    if (count >= MAX) { printf("  Array is full!\n"); pause(); return; }
    for (int i = count; i > 0; i--)
        records[i] = records[i - 1];
    readStudent(&records[0]);
    count++;
    printf("\n  ✔  Student inserted at beginning.\n");
    pause();
}
 
/* 2. Insert at End */
void insertAtEnd() {
    printHeader("INSERT AT END");
    if (count >= MAX) { printf("  Array is full!\n"); pause(); return; }
    readStudent(&records[count]);
    count++;
    printf("\n  ✔  Student inserted at end.\n");
    pause();
}
 
/* 3. Insert at Given Position */
void insertAtPosition() {
    printHeader("INSERT AT GIVEN POSITION");
    if (count >= MAX) { printf("  Array is full!\n"); pause(); return; }
    int pos;
    printf("  Enter position (1 to %d): ", count + 1);
    scanf("%d", &pos);
    clearInputBuffer();
    if (pos < 1 || pos > count + 1) { printf("  Invalid position!\n"); pause(); return; }
    for (int i = count; i >= pos; i--)
        records[i] = records[i - 1];
    readStudent(&records[pos - 1]);
    count++;
    printf("\n  ✔  Student inserted at position %d.\n", pos);
    pause();
}
 
/* 4. Insert After Given Position */
void insertAfterPosition() {
    printHeader("INSERT AFTER GIVEN POSITION");
    if (count >= MAX) { printf("  Array is full!\n"); pause(); return; }
    if (count == 0)   { printf("  No records exist yet. Use Insert at End.\n"); pause(); return; }
    int pos;
    printf("  Insert after position (1 to %d): ", count);
    scanf("%d", &pos);
    clearInputBuffer();
    if (pos < 1 || pos > count) { printf("  Invalid position!\n"); pause(); return; }
    for (int i = count; i > pos; i--)
        records[i] = records[i - 1];
    readStudent(&records[pos]);
    count++;
    printf("\n  ✔  Student inserted after position %d.\n", pos);
    pause();
}
 
/* 5. Insert Before Given Position */
void insertBeforePosition() {
    printHeader("INSERT BEFORE GIVEN POSITION");
    if (count >= MAX) { printf("  Array is full!\n"); pause(); return; }
    if (count == 0)   { printf("  No records exist yet. Use Insert at Beginning.\n"); pause(); return; }
    int pos;
    printf("  Insert before position (1 to %d): ", count);
    scanf("%d", &pos);
    clearInputBuffer();
    if (pos < 1 || pos > count) { printf("  Invalid position!\n"); pause(); return; }
    /* Insert before pos  =  insert at pos */
    for (int i = count; i >= pos; i--)
        records[i] = records[i - 1];
    readStudent(&records[pos - 1]);
    count++;
    printf("\n  ✔  Student inserted before position %d.\n", pos);
    pause();
}
 
/* ═══════════════════════════════════════════════════
 *               DELETE OPERATIONS
 * ═══════════════════════════════════════════════════ */
 
void shiftLeft(int from) {
    for (int i = from; i < count - 1; i++)
        records[i] = records[i + 1];
    count--;
}
 
/* 6. Delete at Beginning */
void deleteAtBeginning() {
    printHeader("DELETE AT BEGINNING");
    if (count == 0) { printf("  No records to delete!\n"); pause(); return; }
    printf("  Deleting: "); printStudentRow(0, records[0]);
    shiftLeft(0);
    printf("\n  ✔  First record deleted.\n");
    pause();
}
 
/* 7. Delete at End */
void deleteAtEnd() {
    printHeader("DELETE AT END");
    if (count == 0) { printf("  No records to delete!\n"); pause(); return; }
    printf("  Deleting: "); printStudentRow(count - 1, records[count - 1]);
    count--;
    printf("\n  ✔  Last record deleted.\n");
    pause();
}
 
/* 8. Delete at Given Position */
void deleteAtPosition() {
    printHeader("DELETE AT GIVEN POSITION");
    if (count == 0) { printf("  No records to delete!\n"); pause(); return; }
    int pos;
    printf("  Enter position to delete (1 to %d): ", count);
    scanf("%d", &pos);
    clearInputBuffer();
    if (pos < 1 || pos > count) { printf("  Invalid position!\n"); pause(); return; }
    printf("  Deleting: "); printStudentRow(pos - 1, records[pos - 1]);
    shiftLeft(pos - 1);
    printf("\n  ✔  Record at position %d deleted.\n", pos);
    pause();
}
 
/* 9. Delete After Given Position */
void deleteAfterPosition() {
    printHeader("DELETE AFTER GIVEN POSITION");
    if (count <= 1) { printf("  Not enough records!\n"); pause(); return; }
    int pos;
    printf("  Delete after position (1 to %d): ", count - 1);
    scanf("%d", &pos);
    clearInputBuffer();
    if (pos < 1 || pos >= count) { printf("  Invalid position!\n"); pause(); return; }
    printf("  Deleting: "); printStudentRow(pos, records[pos]);
    shiftLeft(pos);
    printf("\n  ✔  Record after position %d deleted.\n", pos);
    pause();
}
 
/* 10. Delete Before Given Position */
void deleteBeforePosition() {
    printHeader("DELETE BEFORE GIVEN POSITION");
    if (count <= 1) { printf("  Not enough records!\n"); pause(); return; }
    int pos;
    printf("  Delete before position (2 to %d): ", count);
    scanf("%d", &pos);
    clearInputBuffer();
    if (pos < 2 || pos > count) { printf("  Invalid position!\n"); pause(); return; }
    printf("  Deleting: "); printStudentRow(pos - 2, records[pos - 2]);
    shiftLeft(pos - 2);
    printf("\n  ✔  Record before position %d deleted.\n", pos);
    pause();
}
 
/* ═══════════════════════════════════════════════════
 *               UPDATE OPERATION
 * ═══════════════════════════════════════════════════ */
 
void updateRecord() {
    printHeader("UPDATE STUDENT RECORD");
    if (count == 0) { printf("  No records to update!\n"); pause(); return; }
    int pos;
    printf("  Enter position to update (1 to %d): ", count);
    scanf("%d", &pos);
    clearInputBuffer();
    if (pos < 1 || pos > count) { printf("  Invalid position!\n"); pause(); return; }
    printf("\n  Current record:\n");
    printStudentRow(pos - 1, records[pos - 1]);
    printf("\n  Enter new details:\n");
    readStudent(&records[pos - 1]);
    printf("\n  ✔  Record at position %d updated.\n", pos);
    pause();
}
 
/* ═══════════════════════════════════════════════════
 *               DISPLAY OPERATION
 * ═══════════════════════════════════════════════════ */
 
void displayAll() {
    printHeader("ALL STUDENT RECORDS");
    if (count == 0) {
        printf("  No records found.\n");
        pause();
        return;
    }
    printLine('-', 75);
    printf("  %-4s %-6s %-20s %-5s %-8s %s\n",
           "Pos", "ID", "Name", "Age", "Marks", "Branch");
    printLine('-', 75);
    for (int i = 0; i < count; i++)
        printStudentRow(i, records[i]);
    printLine('-', 75);
    printf("  Total Records: %d\n", count);
    pause();
}
 
/* ═══════════════════════════════════════════════════
 *               INSERT SUB-MENU
 * ═══════════════════════════════════════════════════ */
 
void insertMenu() {
    int ch;
    do {
        printHeader("INSERT OPERATIONS");
        printf("  1. Insert at Beginning\n");
        printf("  2. Insert at End\n");
        printf("  3. Insert at Given Position\n");
        printf("  4. Insert After a Position\n");
        printf("  5. Insert Before a Position\n");
        printf("  0. Back to Main Menu\n");
        printLine('-', 55);
        printf("  Choice: ");
        scanf("%d", &ch);
        clearInputBuffer();
        switch (ch) {
            case 1: insertAtBeginning();  break;
            case 2: insertAtEnd();        break;
            case 3: insertAtPosition();   break;
            case 4: insertAfterPosition();  break;
            case 5: insertBeforePosition(); break;
            case 0: break;
            default: printf("  Invalid choice!\n");
        }
    } while (ch != 0);
}
 
/* ═══════════════════════════════════════════════════
 *               DELETE SUB-MENU
 * ═══════════════════════════════════════════════════ */
 
void deleteMenu() {
    int ch;
    do {
        printHeader("DELETE OPERATIONS");
        printf("  1. Delete at Beginning\n");
        printf("  2. Delete at End\n");
        printf("  3. Delete at Given Position\n");
        printf("  4. Delete After a Position\n");
        printf("  5. Delete Before a Position\n");
        printf("  0. Back to Main Menu\n");
        printLine('-', 55);
        printf("  Choice: ");
        scanf("%d", &ch);
        clearInputBuffer();
        switch (ch) {
            case 1: deleteAtBeginning();   break;
            case 2: deleteAtEnd();         break;
            case 3: deleteAtPosition();    break;
            case 4: deleteAfterPosition(); break;
            case 5: deleteBeforePosition(); break;
            case 0: break;
            default: printf("  Invalid choice!\n");
        }
    } while (ch != 0);
}
 
/* ═══════════════════════════════════════════════════
 *                   MAIN MENU
 * ═══════════════════════════════════════════════════ */
 
void mainMenu() {
    int ch;
    do {
        printHeader("MAIN MENU");
        printf("  1. Insert Operations\n");
        printf("  2. Delete Operations\n");
        printf("  3. Update a Record\n");
        printf("  4. Display All Records\n");
        printf("  0. Logout & Exit\n");
        printLine('-', 55);
        printf("  Choice: ");
        scanf("%d", &ch);
        clearInputBuffer();
        switch (ch) {
            case 1: insertMenu();   break;
            case 2: deleteMenu();   break;
            case 3: updateRecord(); break;
            case 4: displayAll();   break;
            case 0:
                printf("\n  Goodbye! Logging out...\n\n");
                break;
            default:
                printf("  Invalid choice! Try again.\n");
        }
    } while (ch != 0);
}
 
/* ═══════════════════════════════════════════════════
 *                      MAIN
 * ═══════════════════════════════════════════════════ */
 
int main() {
    if (login())
        mainMenu();
    return 0;
}