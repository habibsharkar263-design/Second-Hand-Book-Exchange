#include <stdio.h>
#include <string.h>

#define MAX 100

/* Nested Structure */
typedef struct {
    int day;
    int month;
    int year;
} Date;

/* Main Book Structure */
typedef struct {
    int bookCode;
    char title[100];
    int age;
    int conditionGrade;
    int sold;
    double originalPrice;
    Date added;
} Book;

/* Function Prototypes */

void displayBanner(int bookCount);
void displayMenu(void);
void readTitle(char str[]);

void showCondition(int grade);
double getConditionFactor(int grade);
double computeResalePrice(Book b);//return price of book after resale

void inputBook(Book *b);
void displayBook(Book b);
void displayAllBooks(Book books[], int bookCount);

void sortByID(Book books[], int bookCount);
void searchByID(Book books[], int bookCount,
                int key, int *pos, int *found);
int binarySearch(Book books[], int low, int high, int key);

void inputBookMenu(Book books[], int *bookCount);
void searchByTitle(Book books[], int bookCount);
void searchIDMenu(Book books[], int bookCount);
void recordSale(Book books[], int bookCount);
void updateBook(Book books[], int bookCount);
void deleteBook(Book books[], int *bookCount);
void stockReport(Book books[], int bookCount);

void saveToFile(Book books[], int bookCount);
void loadFromFile(Book books[], int *bookCount);


/* Main Function */

int main(void) {

    Book books[MAX];

    int bookCount = 0;
    int choice;
    int key, pos, found;

    loadFromFile(books, &bookCount);

    displayBanner(bookCount);

    do {

        displayMenu();

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                inputBookMenu(books, &bookCount);
                break;

            case 2:

                printf("\nEnter Book Code: ");
                scanf("%d", &key);

                searchByID(books, bookCount,
                           key, &pos, &found);

                if (found == 1) {

                    printf("\nResale Price: %.2lf BDT\n",
                           computeResalePrice(books[pos]));

                    displayBook(books[pos]);
                }
                else {
                    printf("\nBook not found!\n");
                }
                break;

            case 3:
                recordSale(books, bookCount);
                break;

            case 4:
                searchByTitle(books, bookCount);
                break;

            case 5:
                stockReport (books, bookCount);
                break;

            case 6:
                saveToFile(books, bookCount);
                loadFromFile(books, &bookCount);
                printf("\nData saved and loaded successfully!\n");
                break;

            case 7:
                searchIDMenu(books, bookCount);
                break;

            case 8:
                updateBook(books, bookCount);
                break;

            case 9:
                deleteBook(books, &bookCount);
                break;

            case 10:
                displayAllBooks(books, bookCount);
                break;

            case 11:
                saveToFile(books, bookCount);
                printf("\nThank you for using our system!\n");
                break;

            default:
                printf("\nInvalid choice! Please choose 1-11.\n");
        }

    } while (choice != 11);

    return 0;
}


/* Function Definitions */


/* Displays project banner */

void displayBanner(int bookCount) {

    printf("\n====================================\n");
    printf("     SECOND-HAND BOOK EXCHANGE\n");
    printf("====================================\n");

    printf("Total books loaded: %d\n", bookCount);
}


/* Displays menu */

void displayMenu(void) {

    printf("\n1. List a Book\n");//(to entry new book)

    printf("2. Quote a Resale Price\n");/*first find out the book then
                                         return the resale price*/
    printf("3. Record a Sale\n");/*if you want t0 change book status 
                                   (sold or unsold or not available?)*/

    printf("4. Search by Title\n");/*(shows every book that contains the title
                                     or part of the title)*/
    printf("5. Stock Value Report\n");/*shows total sold item value,sold book 
                                         codes,and books number acroding to condition
                                         (sold or unsold)*/

    printf("6. Save & Load\n");/*saves current data to a file and loads data from 
                                a file(to write and save)*/

    printf("7. Search by Book Code\n");/*sorts books by code and searches
                                     for a specific book through binary search*/
    printf("8. Update Book\n");/*allows updating book information which one you
                                 saved before*/

    printf("9. Delete Book\n");/*allows deleting a book from the inventory*/

    printf("10. List All Books\n");/*displays all books in the inventory*/

    printf("11. Exit\n");/*exits the program*/
}


/* Reads a string */

void readTitle(char str[]) {

    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF);

    fgets(str, 100, stdin);

    str[strcspn(str, "\n")] = '\0';
}


/* Calculates condition factor */

double getConditionFactor(int grade) {

    double factor;

    switch (grade) {

        case 1:
            factor = 1.00;
            break;

        case 2:
            factor = 0.80;
            break;

        case 3:
            factor = 0.60;
            break;

        default:
            factor = 0;
    }

    return factor;
}


/* Calculates resale price */

double computeResalePrice(Book b) {

    double price;

    if (b.age > 6) {
        price = b.originalPrice * 0.05;
    }
    else if (b.age >= 0) {
        price = b.originalPrice *
                (1.0 - 0.15 * (double)b.age);
    }
    else {
        price = 0;
    }

    price = price * getConditionFactor(b.conditionGrade);

    if (price < 0) {
        price = 0;
    }

    return price;
}


/* Displays condition */

void showCondition(int grade) {

    if (grade == 1) {
        printf("Condition: Excellent\n");
    }
    else if (grade == 2) {
        printf("Condition: Good\n");
    }
    else if (grade == 3) {
        printf("Condition: Poor\n");
    }
}


/* Takes input of one book */

void inputBook(Book *b) {

    printf("\nEnter Book Code: ");
    scanf("%d", &b->bookCode);

    printf("Enter Original Price: ");
    scanf("%lf", &b->originalPrice);

    printf("Enter Book Age: ");
    scanf("%d", &b->age);

    printf("Enter Condition Grade (1-3): ");
    scanf("%d", &b->conditionGrade);

    printf("Enter Book Title: ");
    readTitle(b->title);

    printf("Enter Added Date (DD MM YYYY): ");

    scanf("%d %d %d",
          &b->added.day,
          &b->added.month,
          &b->added.year);

    b->sold = 0;
}


/* Displays one complete Book record */

void displayBook(Book b) {

    printf("\n---------- BOOK INFORMATION ----------\n");

    printf("Book Code: %d\n", b.bookCode);
    printf("Title: %s\n", b.title);
    printf("Original Price: %.2lf BDT\n", b.originalPrice);
    printf("Age: %d years\n", b.age);
    printf("Condition Grade: %d\n", b.conditionGrade);

    showCondition(b.conditionGrade);

    printf("Condition Factor: %.2lf\n",
           getConditionFactor(b.conditionGrade));

    printf("Resale Price: %.2lf BDT\n",
           computeResalePrice(b));

    printf("Added Date: %02d/%02d/%04d\n",
           b.added.day, b.added.month, b.added.year);

    if (b.sold == 1) {
        printf("Sold: Yes\n");
    }
    else {
        printf("Sold: No\n");
    }
}


/* Displays all books */

void displayAllBooks(Book books[], int bookCount) {

    int i;

    if (bookCount == 0) {
        printf("\nNo books available!\n");
        return;
    }

    printf("\n---------------- ALL BOOKS ----------------\n");

    printf("%-8s %-25s %-8s %-12s %-8s\n",
           "CODE", "TITLE", "AGE", "PRICE", "SOLD");

    for (i = 0; i < bookCount; i++) {

        printf("%-8d %-25.25s %-8d %-12.2lf %-8s\n",
               books[i].bookCode,
               books[i].title,
               books[i].age,
               books[i].originalPrice,
               books[i].sold == 1 ? "Yes" : "No");
    }
}


/* Sorts books by ID using insertion sort */

void sortByID(Book books[], int bookCount) {

    int i, j;

    Book temp;

    for (i = 1; i < bookCount; i++) {

        temp = books[i];

        j = i - 1;

        while (j >= 0 &&
               books[j].bookCode > temp.bookCode) {

            books[j + 1] = books[j];

            j--;
        }

        books[j + 1] = temp;

    }
}


/* Recursive Binary Search,returns index if found, -1 otherwise */

int binarySearch(Book books[], int low, int high, int key) {

    int mid;

    if (low > high) {
        return -1;
    }

    mid = (low + high) / 2;

    if (books[mid].bookCode == key) {
        return mid;
    }

    if (key < books[mid].bookCode) {
        return binarySearch(books, low, mid - 1, key);
    }

    return binarySearch(books, mid + 1, high, key);
}


/* Searches by ID */

void searchByID(Book books[], int bookCount, int key,
                int *pos, int *found) {

    sortByID(books, bookCount);

    *pos = binarySearch(books, 0, bookCount - 1, key);

    if (*pos == -1) {
        *found = 0;
    }
    else {
        *found = 1;
    }
}


/* Adds a new book */

void inputBookMenu(Book books[], int *bookCount) {

    Book b;

    int pos, found, i;

    if (*bookCount >= MAX) {
        printf("\nBook storage is full!\n");
        return;
    }

    inputBook(&b);

    if (b.bookCode <= 0) {
        printf("Invalid book code!\n");
        return;
    }

    searchByID(books, *bookCount,
               b.bookCode, &pos, &found);

    if (found == 1) {
        printf("This Book Code already exists!\n");
        return;
    }

    if (b.originalPrice <= 0 || b.age < 0 ||
        b.conditionGrade < 1 || b.conditionGrade > 3 ||
        b.title[0] == '\0' ||
        b.added.day < 1 || b.added.day > 31 ||
        b.added.month < 1 || b.added.month > 12 ||
        b.added.year < 1) {

        printf("Invalid book information!\n");
        return;
    }

    for (i = 0; i < *bookCount; i++) {

        if (strcmp(books[i].title, b.title) == 0) {
            printf("This book title already exists!\n");
            return;
        }
    }

    books[*bookCount] = b;//store book information in books array

    (*bookCount)++;

    sortByID(books, *bookCount);

    showCondition(b.conditionGrade);

    printf("\nBook listed successfully!\n");
}


/* Search menu by ID */

void searchIDMenu(Book books[], int bookCount) {

    int key, pos, found;

    printf("\nEnter Book Code: ");
    scanf("%d", &key);

    searchByID(books, bookCount,
               key, &pos, &found);

    if (found == 1) {
        displayBook(books[pos]);
    }
    else {
        printf("\nBook not found!\n");
    }
}


/* Searches book by partial title */

void searchByTitle(Book books[], int bookCount) {

    char key[100];

    int i, found = 0;

    printf("\nEnter Book Title or Part of Title: ");
    readTitle(key);

    for (i = 0; i < bookCount; i++) {

        if (strstr(books[i].title, key) != NULL) {

            displayBook(books[i]);

            found = 1;
        }
    }

    if (found == 0) {
        printf("\nNo matching book found!\n");
    }
}


/* Records a sale */

void recordSale(Book books[], int bookCount) {

    int key, pos, found;

    printf("\nEnter Book Code: ");
    scanf("%d", &key);

    searchByID(books, bookCount,
               key, &pos, &found);

    if (found == 0) {
        printf("\nBook not found!\n");
    }
    else if (books[pos].sold == 1) {
        printf("\nThis book has already been sold.\n");
    }
    else {

        books[pos].sold = 1;

        printf("\nSale recorded successfully!\n");

        printf("Sale Price: %.2lf BDT\n",
               computeResalePrice(books[pos]));
    }
}


/* Updates book information */

void updateBook(Book books[], int bookCount) {

    int key, pos, found;

    Book b;

    printf("\nEnter Book Code: ");
    scanf("%d", &key);

    searchByID(books, bookCount,
               key, &pos, &found);

    if (found == 0) {
        printf("\nBook not found!\n");
        return;
    }

    printf("\nEnter New Original Price: ");
    scanf("%lf", &b.originalPrice);

    printf("Enter New Age: ");
    scanf("%d", &b.age);

    printf("Enter New Condition Grade (1-3): ");
    scanf("%d", &b.conditionGrade);

    printf("Enter New Book Title: ");
    readTitle(b.title);

    if (b.originalPrice <= 0 || b.age < 0 ||
        b.conditionGrade < 1 || b.conditionGrade > 3 ||
        b.title[0] == '\0') {

        printf("Invalid book information!\n");
        return;
    }

    b.bookCode = books[pos].bookCode;
    b.sold = books[pos].sold;
    b.added = books[pos].added;

    books[pos] = b;

    printf("\nBook updated successfully!\n");
}


/* Deletes a book by shifting complete records */

void deleteBook(Book books[], int *bookCount) {

    int key, pos, found, i;

    printf("\nEnter Book Code: ");
    scanf("%d", &key);

    searchByID(books, *bookCount,
               key, &pos, &found);

    if (found == 0) {
        printf("\nBook not found!\n");
        return;
    }

    for (i = pos; i < *bookCount - 1; i++) {

        books[i] = books[i + 1];

    }

    (*bookCount)--;

    printf("\nBook deleted successfully!\n");
}


/* Two-dimensional array stock report */

void stockReport(Book books[], int bookCount) {

    int report[3][2] = {0};

    int i;

    double grandTotal = 0;

    for (i = 0; i < bookCount; i++) {

        report[books[i].conditionGrade - 1][books[i].sold]++;

        if (books[i].sold == 0) {
            grandTotal += computeResalePrice(books[i]);
        }
    }

    printf("\n---------- STOCK VALUE REPORT ----------\n");

    printf("Total Books: %d\n", bookCount);

    printf("\nCondition       Unsold       Sold\n");

    for (i = 0; i < 3; i++) {

        printf("%-16d %-12d %d\n",
               i + 1, report[i][0], report[i][1]);
    }

    printf("\nAvailable Books: ");

    for (i = 0; i < bookCount; i++) {

        if (books[i].sold == 0) {
            printf("%d ", books[i].bookCode);
        }
    }

    printf("\nTotal Stock Value: %.2lf BDT\n", grandTotal);
}


/* Saves complete Book records */

void saveToFile(Book books[], int bookCount) {

    FILE *fp;

    int i;

    fp = fopen("books.txt", "w");

    if (fp == NULL) {
        printf("\nCannot open file!\n");
        return;
    }

    for (i = 0; i < bookCount; i++) {

        fprintf(fp, "%d|%s|%d|%d|%.2lf|%d|%d|%d|%d\n",

                books[i].bookCode,
                books[i].title,
                books[i].age,
                books[i].conditionGrade,
                books[i].originalPrice,
                books[i].sold,
                books[i].added.day,
                books[i].added.month,
                books[i].added.year);
    }

    fclose(fp);

    printf("\nData saved successfully!\n");
}


/* Loads complete Book records */

void loadFromFile(Book books[], int *bookCount) {

    FILE *fp;

    Book b;

    int count = 0;

    fp = fopen("books.txt", "r");

    if (fp == NULL) {
        return;
    }

    while (count < MAX &&

           fscanf(fp, "%d|%99[^|]|%d|%d|%lf|%d|%d|%d|%d",

                  &b.bookCode,
                  b.title,
                  &b.age,
                  &b.conditionGrade,
                  &b.originalPrice,
                  &b.sold,
                  &b.added.day,
                  &b.added.month,
                  &b.added.year) == 9) {

        if (b.bookCode > 0 &&
            b.age >= 0 &&
            b.conditionGrade >= 1 &&
            b.conditionGrade <= 3 &&
            b.originalPrice > 0 &&
            b.added.day >= 1 &&
            b.added.day <= 31 &&
            b.added.month >= 1 &&
            b.added.month <= 12) {

            books[count] = b;

            count++;
        }

    }

    *bookCount = count;

    fclose(fp);

    sortByID(books, *bookCount);
}