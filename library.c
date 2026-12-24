/* Library Book Catalog and Borrowing System */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BOOKS 100
#define LEN 100

struct Book {
    int id;
    char title[LEN];
    char author[LEN];
    char category[LEN];
    int total;
    int available;
};

struct Book books[MAX_BOOKS];
int count = 0;

/* Reads one line of text; exits if input ends */
void readText(const char *prompt, char *out)
{
    char line[LEN];
    do {
        printf("%s", prompt);
        if (fgets(line, sizeof line, stdin) == NULL)
            exit(0);
        if (strchr(line, '\n') == NULL) {   /* discard extra characters */
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;
        }
        line[strcspn(line, "\n")] = '\0';
    } while (line[0] == '\0');
    strcpy(out, line);
}

/* Reads a whole number that is 0 or more */
int readNumber(const char *prompt)
{
    char line[LEN], extra;
    int n;
    while (1) {
        readText(prompt, line);
        if (sscanf(line, "%d %c", &n, &extra) == 1 && n >= 0)
            return n;
        printf("Please enter a valid number.\n");
    }
}

void toLower(const char *src, char *dest)
{
    int i;
    for (i = 0; src[i] != '\0'; i++)
        dest[i] = (char)tolower((unsigned char)src[i]);
    dest[i] = '\0';
}

/* Case-insensitive partial match */
int contains(const char *text, const char *key)
{
    char a[LEN], b[LEN];
    toLower(text, a);
    toLower(key, b);
    return strstr(a, b) != NULL;
}

int findById(int id)
{
    for (int i = 0; i < count; i++)
        if (books[i].id == id)
            return i;
    return -1;
}

void printBook(const struct Book *b)
{
    printf("ID: %d | %s | %s | %s | Available: %d/%d\n",
           b->id, b->title, b->author, b->category, b->available, b->total);
}

void displayBooks(void)
{
    if (count == 0)
        printf("Catalog is empty.\n");
    for (int i = 0; i < count; i++)
        printBook(&books[i]);
}

void addBook(void)
{
    struct Book b;
    if (count == MAX_BOOKS) {
        printf("Catalog is full.\n");
        return;
    }
    b.id = readNumber("Book ID: ");
    if (findById(b.id) != -1) {
        printf("This ID already exists.\n");
        return;
    }
    readText("Title: ", b.title);
    readText("Author: ", b.author);
    readText("Category: ", b.category);
    b.total = readNumber("Total copies: ");
    if (b.total == 0) {
        printf("Total copies must be at least 1.\n");
        return;
    }
    b.available = b.total;
    books[count++] = b;
    printf("Book added.\n");
}

void searchBooks(void)
{
    char key[LEN];
    int found = 0;
    int choice = readNumber("Search by 1.Title 2.Author 3.ID: ");

    if (choice == 3) {
        int i = findById(readNumber("Book ID: "));
        if (i != -1) {
            printBook(&books[i]);
            found = 1;
        }
    } else if (choice == 1 || choice == 2) {
        readText("Search text: ", key);
        for (int i = 0; i < count; i++) {
            if (contains(choice == 1 ? books[i].title : books[i].author, key)) {
                printBook(&books[i]);
                found = 1;
            }
        }
    } else {
        printf("Invalid choice.\n");
        return;
    }
    if (!found)
        printf("No book found.\n");
}

void issueBook(void)
{
    int i = findById(readNumber("Book ID to issue: "));
    if (i == -1)
        printf("Book not found.\n");
    else if (books[i].available == 0)
        printf("No copies available.\n");
    else {
        books[i].available--;
        printf("Book issued. Copies left: %d\n", books[i].available);
    }
}

void returnBook(void)
{
    int i = findById(readNumber("Book ID to return: "));
    if (i == -1)
        printf("Book not found.\n");
    else if (books[i].available == books[i].total)
        printf("All copies are already in the library.\n");
    else {
        books[i].available++;
        printf("Book returned. Copies available: %d\n", books[i].available);
    }
}

int compareTitle(const void *a, const void *b)
{
    char x[LEN], y[LEN];
    toLower(((const struct Book *)a)->title, x);
    toLower(((const struct Book *)b)->title, y);
    return strcmp(x, y);
}

/* Most available copies first */
int compareAvailability(const void *a, const void *b)
{
    int x = ((const struct Book *)a)->available;
    int y = ((const struct Book *)b)->available;
    return y - x;
}

void sortBooks(void)
{
    int choice = readNumber("Sort by 1.Title 2.Availability: ");
    if (choice != 1 && choice != 2) {
        printf("Invalid choice.\n");
        return;
    }
    qsort(books, count, sizeof books[0],
          choice == 1 ? compareTitle : compareAvailability);
    displayBooks();
}

int main(void)
{
    while (1) {
        printf("\n--- Library Menu ---\n"
               "1.Add  2.Search  3.Issue  4.Return  5.Sort  6.Display  0.Exit\n");
        switch (readNumber("Choice: ")) {
        case 1: addBook(); break;
        case 2: searchBooks(); break;
        case 3: issueBook(); break;
        case 4: returnBook(); break;
        case 5: sortBooks(); break;
        case 6: displayBooks(); break;
        case 0: printf("Goodbye!\n"); return 0;
        default: printf("Invalid choice.\n");
        }
    }
}
