#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TITLE  100
#define MAX_AUTHOR 100
#define MAX_ISBN   20
#define MAX_GENRE  50
#define MAX_NAME   100
#define MAX_DATE   20

/* ─────────────────────────────────────────────
   NODE STRUCTURE
───────────────────────────────────────────── */
typedef struct Book {
    int  bookID;
    char title[MAX_TITLE];
    char author[MAX_AUTHOR];
    char isbn[MAX_ISBN];
    int  year;
    char genre[MAX_GENRE];
    int  isIssued;
    char issuedTo[MAX_NAME];
    char issueDate[MAX_DATE];
    char dueDate[MAX_DATE];
    struct Book *next;
} Book;

/* Global list heads and book counter */
Book *availHead   = NULL;
Book *issuedHead  = NULL;
int   bookCounter = 0;

/* ─────────────────────────────────────────────
   HELPER: count nodes in a list
───────────────────────────────────────────── */
int countList(Book *head) {
    int n = 0;
    while (head) { n++; head = head->next; }
    return n;
}

/* ─────────────────────────────────────────────
   HELPER: free entire list
───────────────────────────────────────────── */
void freeList(Book *head) {
    while (head) {
        Book *tmp = head->next;
        free(head);
        head = tmp;
    }
}

/* ─────────────────────────────────────────────
   DISPLAY MENU
───────────────────────────────────────────── */
void displayMenu(void) {
    printf("\n========================================\n");
    printf("      LIBRARY MANAGEMENT SYSTEM\n");
    printf("========================================\n");
    printf(" 1. Add Book\n");
    printf(" 2. Delete Book\n");
    printf(" 3. Issue Book\n");
    printf(" 4. Return Book\n");
    printf(" 5. Search by Title\n");
    printf(" 6. Search by Author\n");
    printf(" 7. Display Available Books\n");
    printf(" 8. Display Issued Books\n");
    printf(" 9. Display All Books\n");
    printf(" 0. Exit\n");
    printf("========================================\n");
}

/* ─────────────────────────────────────────────
   ADD BOOK
───────────────────────────────────────────── */
void addBook(void) {
    Book *newNode = (Book *)malloc(sizeof(Book));
    if (!newNode) {
        printf("[ERROR] Memory allocation failed.\n");
        return;
    }

    newNode->bookID = ++bookCounter;

    printf("Enter Title   : "); scanf(" %[^\n]", newNode->title);
    printf("Enter Author  : "); scanf(" %[^\n]", newNode->author);
    printf("Enter ISBN    : "); scanf(" %s",      newNode->isbn);
    printf("Enter Year    : "); scanf(" %d",     &newNode->year);
    printf("Enter Genre   : "); scanf(" %[^\n]", newNode->genre);

    newNode->isIssued = 0;
    strcpy(newNode->issuedTo,  "");
    strcpy(newNode->issueDate, "");
    strcpy(newNode->dueDate,   "");
    newNode->next = NULL;

    /* Append to end of available list */
    if (!availHead) {
        availHead = newNode;
    } else {
        Book *cur = availHead;
        while (cur->next) cur = cur->next;
        cur->next = newNode;
    }

    printf("[OK] Book added successfully. ID = %d\n", newNode->bookID);
}

/* ─────────────────────────────────────────────
   DELETE BOOK
───────────────────────────────────────────── */
void deleteBook(int id) {
    Book *prev = NULL, *cur = availHead;
    int fromIssued = 0;

    /* Search available list */
    while (cur && cur->bookID != id) { prev = cur; cur = cur->next; }

    /* If not found, search issued list */
    if (!cur) {
        prev = NULL; cur = issuedHead; fromIssued = 1;
        while (cur && cur->bookID != id) { prev = cur; cur = cur->next; }
    }

    if (!cur) { printf("[ERROR] Book ID %d not found.\n", id); return; }

    if (fromIssued) {
        if (prev) prev->next = cur->next; else issuedHead = cur->next;
    } else {
        if (prev) prev->next = cur->next; else availHead  = cur->next;
    }

    printf("[OK] Book \"%s\" (ID %d) deleted.\n", cur->title, cur->bookID);
    free(cur);
    cur = NULL;
}

/* ─────────────────────────────────────────────
   ISSUE BOOK — move node: available → issued
───────────────────────────────────────────── */
void issueBook(int id) {
    Book *prev = NULL, *cur = availHead;
    while (cur && cur->bookID != id) { prev = cur; cur = cur->next; }

    if (!cur) {
        printf("[ERROR] Book ID %d not found in available list.\n", id);
        return;
    }

    /* Remove from available list */
    if (prev) prev->next = cur->next; else availHead = cur->next;

    /* Collect member info */
    printf("Issue to member        : "); scanf(" %[^\n]", cur->issuedTo);
    printf("Issue date (DD/MM/YYYY): "); scanf(" %s",     cur->issueDate);
    printf("Due date   (DD/MM/YYYY): "); scanf(" %s",     cur->dueDate);

    cur->isIssued = 1;
    cur->next     = NULL;

    /* Append to issued list */
    if (!issuedHead) {
        issuedHead = cur;
    } else {
        Book *tail = issuedHead;
        while (tail->next) tail = tail->next;
        tail->next = cur;
    }

    printf("[OK] Book \"%s\" issued to %s. Due: %s\n",
           cur->title, cur->issuedTo, cur->dueDate);
}

/* ─────────────────────────────────────────────
   RETURN BOOK — move node: issued → available
───────────────────────────────────────────── */
void returnBook(int id) {
    Book *prev = NULL, *cur = issuedHead;
    while (cur && cur->bookID != id) { prev = cur; cur = cur->next; }

    if (!cur) {
        printf("[ERROR] Book ID %d not found in issued list.\n", id);
        return;
    }

    /* Remove from issued list */
    if (prev) prev->next = cur->next; else issuedHead = cur->next;

    /* Reset fields */
    cur->isIssued = 0;
    strcpy(cur->issuedTo,  "");
    strcpy(cur->issueDate, "");
    strcpy(cur->dueDate,   "");
    cur->next = NULL;

    /* Append back to available list */
    if (!availHead) {
        availHead = cur;
    } else {
        Book *tail = availHead;
        while (tail->next) tail = tail->next;
        tail->next = cur;
    }

    printf("[OK] Book ID %d returned and marked as available.\n", id);
}

/* ─────────────────────────────────────────────
   SEARCH BY TITLE — case-insensitive substring
───────────────────────────────────────────── */
void searchByTitle(const char *query) {
    char lq[MAX_TITLE], lt[MAX_TITLE];
    int  i, found = 0;

    for (i = 0; query[i]; i++) lq[i] = (char)tolower((unsigned char)query[i]);
    lq[i] = '\0';

    printf("\n--- Search Results (Title: \"%s\") ---\n", query);

    Book *cur = availHead;
    while (cur) {
        for (i = 0; cur->title[i]; i++) lt[i] = (char)tolower((unsigned char)cur->title[i]);
        lt[i] = '\0';
        if (strstr(lt, lq)) {
            printf("  ID:%-4d | %-38s | %-22s | %d | [Available]\n",
                   cur->bookID, cur->title, cur->author, cur->year);
            found++;
        }
        cur = cur->next;
    }

    cur = issuedHead;
    while (cur) {
        for (i = 0; cur->title[i]; i++) lt[i] = (char)tolower((unsigned char)cur->title[i]);
        lt[i] = '\0';
        if (strstr(lt, lq)) {
            printf("  ID:%-4d | %-38s | %-22s | %d | [Issued to: %s]\n",
                   cur->bookID, cur->title, cur->author, cur->year, cur->issuedTo);
            found++;
        }
        cur = cur->next;
    }

    if (!found) printf("  No books found matching title \"%s\".\n", query);
    else        printf("  Total matches: %d\n", found);
}

/* ─────────────────────────────────────────────
   SEARCH BY AUTHOR — case-insensitive substring
───────────────────────────────────────────── */
void searchByAuthor(const char *query) {
    char lq[MAX_AUTHOR], la[MAX_AUTHOR];
    int  i, found = 0;

    for (i = 0; query[i]; i++) lq[i] = (char)tolower((unsigned char)query[i]);
    lq[i] = '\0';

    printf("\n--- Search Results (Author: \"%s\") ---\n", query);

    Book *cur = availHead;
    while (cur) {
        for (i = 0; cur->author[i]; i++) la[i] = (char)tolower((unsigned char)cur->author[i]);
        la[i] = '\0';
        if (strstr(la, lq)) {
            printf("  ID:%-4d | %-38s | %-22s | %d | [Available]\n",
                   cur->bookID, cur->title, cur->author, cur->year);
            found++;
        }
        cur = cur->next;
    }

    cur = issuedHead;
    while (cur) {
        for (i = 0; cur->author[i]; i++) la[i] = (char)tolower((unsigned char)cur->author[i]);
        la[i] = '\0';
        if (strstr(la, lq)) {
            printf("  ID:%-4d | %-38s | %-22s | %d | [Issued to: %s]\n",
                   cur->bookID, cur->title, cur->author, cur->year, cur->issuedTo);
            found++;
        }
        cur = cur->next;
    }

    if (!found) printf("  No books found matching author \"%s\".\n", query);
    else        printf("  Total matches: %d\n", found);
}

/* ─────────────────────────────────────────────
   DISPLAY AVAILABLE BOOKS
───────────────────────────────────────────── */
void displayAvailable(void) {
    int count = countList(availHead);
    printf("\n--- AVAILABLE BOOKS (%d) ---\n", count);
    printf("%-4s | %-38s | %-22s | %-6s | %-15s\n",
           "ID", "Title", "Author", "Year", "Genre");
    printf("%.95s\n",
           "-----------------------------------------------------------------------------------------------");
    if (!availHead) { printf("  (No available books)\n"); return; }
    Book *cur = availHead;
    while (cur) {
        printf("%-4d | %-38s | %-22s | %-6d | %-15s\n",
               cur->bookID, cur->title, cur->author, cur->year, cur->genre);
        cur = cur->next;
    }
}

/* ─────────────────────────────────────────────
   DISPLAY ISSUED BOOKS
───────────────────────────────────────────── */
void displayIssued(void) {
    int count = countList(issuedHead);
    printf("\n--- ISSUED BOOKS (%d) ---\n", count);
    printf("%-4s | %-33s | %-20s | %-12s | %-12s\n",
           "ID", "Title", "Issued To", "Issue Date", "Due Date");
    printf("%.90s\n",
           "------------------------------------------------------------------------------------------");
    if (!issuedHead) { printf("  (No books currently issued)\n"); return; }
    Book *cur = issuedHead;
    while (cur) {
        printf("%-4d | %-33s | %-20s | %-12s | %-12s\n",
               cur->bookID, cur->title, cur->issuedTo,
               cur->issueDate, cur->dueDate);
        cur = cur->next;
    }
}

/* ─────────────────────────────────────────────
   DISPLAY ALL BOOKS
───────────────────────────────────────────── */
void displayAll(void) {
    int avail  = countList(availHead);
    int issued = countList(issuedHead);
    printf("\n=== ALL BOOKS | Total: %d | Available: %d | Issued: %d ===\n",
           avail + issued, avail, issued);
    displayAvailable();
    displayIssued();
}

/* ─────────────────────────────────────────────
   MAIN
───────────────────────────────────────────── */
int main(void) {
    int  choice, id;
    char query[MAX_TITLE];



    do {
        displayMenu();
        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("[ERROR] Invalid input. Please enter a number.\n");
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1:
                addBook();
                break;

            case 2:
                printf("Enter Book ID to delete: ");
                scanf("%d", &id);
                deleteBook(id);
                break;

            case 3:
                printf("Enter Book ID to issue: ");
                scanf("%d", &id);
                issueBook(id);
                break;

            case 4:
                printf("Enter Book ID to return: ");
                scanf("%d", &id);
                returnBook(id);
                break;

            case 5:
                printf("Enter title to search: ");
                scanf(" %[^\n]", query);
                searchByTitle(query);
                break;

            case 6:
                printf("Enter author to search: ");
                scanf(" %[^\n]", query);
                searchByAuthor(query);
                break;

            case 7:
                displayAvailable();
                break;

            case 8:
                displayIssued();
                break;

            case 9:
                displayAll();
                break;

            case 0:
                printf("\nFreeing memory... Goodbye!\n");
                freeList(availHead);
                freeList(issuedHead);
                availHead  = NULL;
                issuedHead = NULL;
                break;

            default:
                printf("[ERROR] Invalid option. Please choose 0-9.\n");
        }

    } while (choice != 0);

    return 0;
}