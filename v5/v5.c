
#include <stdio.h>
#include <string.h>

#define MAX 100

// Global arrays
int bookCode[MAX];
char title[MAX][100];
int age[MAX];
int conditionGrade[MAX];
int sold[MAX];
double originalPrice[MAX];

int bookCount = 0;
int choice;

// Function prototypes
void displayBanner();
void displayMenu();
void inputBook();
void displayBook(int i);
void displayAllBooks();
void showCondition(int grade);
double getConditionFactor(int grade);
double computeResalePrice(int i);
void searchByID(int key, int *pos, int *found);
void searchByTitle();
void searchIDMenu();
void recordSale();
void updateBook();
void deleteBook();
void stockReport();
void saveToFile();
void loadFromFile();
void readTitle(char str[]);

int main()
{
    loadFromFile();

    displayBanner();

    do
    {
        displayMenu();

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                inputBook();
                break;

            case 2:
            {
                int key, pos, found;

                printf("\nEnter Book Code: ");
                scanf("%d", &key);

                searchByID(key, &pos, &found);

                if (found == 1)
                {
                    printf("\nResale Price: %.2lf BDT\n",
                           computeResalePrice(pos));
                    displayBook(pos);
                }
                else
                {
                    printf("\nBook not found!\n");
                }
                break;
            }

            case 3:
                recordSale();
                break;

            case 4:
                searchByTitle();
                break;

            case 5:
                stockReport();
                break;

            case 6:
                saveToFile();
                loadFromFile();
                printf("\nData saved and loaded successfully!\n");
                break;

            case 7:
                searchIDMenu();
                break;

            case 8:
                updateBook();
                break;

            case 9:
                deleteBook();
                break;

            case 10:
                displayAllBooks();
                break;

            case 11:
                saveToFile();
                printf("\nThank you for using our system!\n");
                break;

            default:
                printf("\nInvalid choice! Please choose 1-11.\n");
        }

    } while (choice != 11);

    return 0;
}

// Displays project banner
void displayBanner()
{
    printf("\n====================================\n");
    printf("     SECOND-HAND BOOK EXCHANGE\n");
    printf("====================================\n");
    printf("Total books loaded: %d\n", bookCount);
}

// Displays menu
void displayMenu()
{
    printf("\n1. List a Book\n");
    printf("2. Quote a Resale Price\n");
    printf("3. Record a Sale\n");
    printf("4. Search by Title\n");
    printf("5. Stock Value Report\n");
    printf("6. Save & Load\n");
    printf("7. Search by Book Code\n");
    printf("8. Update Book\n");
    printf("9. Delete Book\n");
    printf("10. List All Books\n");
    printf("11. Exit\n");
}

// Reads a title
void readTitle(char str[])
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF);

    printf("Enter Book Title: ");
    fgets(str, 100, stdin);

    str[strcspn(str, "\n")] = '\0';
}

// Adds a new book
void inputBook()
{
    int code, pos, found;

    if (bookCount >= MAX)
    {
        printf("\nBook storage is full!\n");
        return;
    }

    printf("\nEnter Book Code: ");
    scanf("%d", &code);

    if (code <= 0)
    {
        printf("Invalid book code!\n");
        return;
    }

    searchByID(code, &pos, &found);

    if (found == 1)
    {
        printf("This Book Code already exists!\n");
        return;
    }

    bookCode[bookCount] = code;

    printf("Enter Original Price: ");
    scanf("%lf", &originalPrice[bookCount]);

    if (originalPrice[bookCount] <= 0)
    {
        printf("Invalid price!\n");
        return;
    }

    printf("Enter Book Age: ");
    scanf("%d", &age[bookCount]);

    if (age[bookCount] < 0)
    {
        printf("Book age cannot be negative!\n");
        return;
    }

    printf("Enter Condition Grade (1-3): ");
    scanf("%d", &conditionGrade[bookCount]);

    if (conditionGrade[bookCount] < 1 ||
        conditionGrade[bookCount] > 3)
    {
        printf("Invalid condition grade!\n");
        return;
    }

    readTitle(title[bookCount]);

    showCondition(conditionGrade[bookCount]);

    sold[bookCount] = 0;

    bookCount++;

    printf("\nBook listed successfully!\n");
}

// Calculates condition factor
double getConditionFactor(int grade)
{
    double factor;

    switch (grade)
    {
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

// Calculates resale price
double computeResalePrice(int i)
{
    double price;

    if (age[i] > 6)
    {
        price = originalPrice[i] * 0.05;
    }
    else
    {
        price = originalPrice[i] * (1 - 0.15 * age[i]);
    }

    price = price * getConditionFactor(conditionGrade[i]);

    if (price < 0)
    {
        price = 0;
    }

    return price;
}

// Displays condition
void showCondition(int grade)
{
    if (grade == 1)
    {
        printf("Condition: Excellent\n");
    }
    else if (grade == 2)
    {
        printf("Condition: Good\n");
    }
    else if (grade == 3)
    {
        printf("Condition: Poor\n");
    }
}

// Displays one book
void displayBook(int i)
{
    printf("\n---------- BOOK INFORMATION ----------\n");

    printf("Book Code: %d\n", bookCode[i]);
    printf("Title: %s\n", title[i]);
    printf("Original Price: %.2lf BDT\n", originalPrice[i]);
    printf("Age: %d years\n", age[i]);
    printf("Condition Grade: %d\n", conditionGrade[i]);

    printf("Condition Factor: %.2lf\n",
           getConditionFactor(conditionGrade[i]));

    printf("Resale Price: %.2lf BDT\n",
           computeResalePrice(i));

    if (sold[i] == 1)
    {
        printf("Sold: Yes\n");
    }
    else
    {
        printf("Sold: No\n");
    }
}

// Displays all books
void displayAllBooks()
{
    int i;

    if (bookCount == 0)
    {
        printf("\nNo books available!\n");
        return;
    }

    printf("\n---------------- ALL BOOKS ----------------\n");

    printf("%-8s %-25s %-8s %-12s %-8s\n",
           "CODE", "TITLE", "AGE", "PRICE", "SOLD");

    for (i = 0; i < bookCount; i++)
    {
        printf("%-8d %-25.25s %-8d %-12.2lf %-8s\n",
               bookCode[i],
               title[i],
               age[i],
               originalPrice[i],
               sold[i] == 1 ? "Yes" : "No");
    }
}

// Searches book by ID using pointer parameters
void searchByID(int key, int *pos, int *found)
{
    int i;

    *pos = -1;
    *found = 0;

    for (i = 0; i < bookCount; i++)
    {
        if (bookCode[i] == key)
        {
            *pos = i;
            *found = 1;
            return;
        }
    }
}

// Search menu by ID
void searchIDMenu()
{
    int key, pos, found;

    printf("\nEnter Book Code: ");
    scanf("%d", &key);

    searchByID(key, &pos, &found);

    if (found == 1)
    {
        displayBook(pos);
    }
    else
    {
        printf("\nBook not found!\n");
    }
}

// Searches book by partial title
void searchByTitle()
{
    char key[100];
    int i, found = 0;

    printf("\nEnter Book Title or Part of Title: ");
    scanf(" %99[^\n]", key);

    for (i = 0; i < bookCount; i++)
    {
        if (strstr(title[i], key) != NULL)
        {
            displayBook(i);
            found = 1;
        }
    }

    if (found == 0)
    {
        printf("\nNo matching book found!\n");
    }
}

// Records a sale
void recordSale()
{
    int key, pos, found;

    printf("\nEnter Book Code: ");
    scanf("%d", &key);

    searchByID(key, &pos, &found);

    if (found == 0)
    {
        printf("\nBook not found!\n");
    }
    else if (sold[pos] == 1)
    {
        printf("\nThis book has already been sold.\n");
    }
    else
    {
        sold[pos] = 1;
        printf("\nSale recorded successfully!\n");
    }
}

// Updates book information
void updateBook()
{
    int key, pos, found;

    printf("\nEnter Book Code: ");
    scanf("%d", &key);

    searchByID(key, &pos, &found);

    if (found == 0)
    {
        printf("\nBook not found!\n");
        return;
    }

    printf("\nEnter New Original Price: ");
    scanf("%lf", &originalPrice[pos]);

    if (originalPrice[pos] <= 0)
    {
        printf("Invalid price!\n");
        return;
    }

    printf("Enter New Age: ");
    scanf("%d", &age[pos]);

    if (age[pos] < 0)
    {
        printf("Invalid age!\n");
        return;
    }

    printf("Enter New Condition Grade (1-3): ");
    scanf("%d", &conditionGrade[pos]);

    if (conditionGrade[pos] < 1 ||
        conditionGrade[pos] > 3)
    {
        printf("Invalid condition grade!\n");
        return;
    }

    readTitle(title[pos]);

    printf("\nBook updated successfully!\n");
}

// Deletes a book
void deleteBook()
{
    int key, pos, found, i;

    printf("\nEnter Book Code: ");
    scanf("%d", &key);

    searchByID(key, &pos, &found);

    if (found == 0)
    {
        printf("\nBook not found!\n");
        return;
    }

    for (i = pos; i < bookCount - 1; i++)
    {
        bookCode[i] = bookCode[i + 1];
        strcpy(title[i], title[i + 1]);
        age[i] = age[i + 1];
        conditionGrade[i] = conditionGrade[i + 1];
        sold[i] = sold[i + 1];
        originalPrice[i] = originalPrice[i + 1];
    }

    bookCount--;

    printf("\nBook deleted successfully!\n");
}

// Two-dimensional array report
void stockReport()
{
    int report[3][2] = {0};
    int i, j;
    double grandTotal = 0;

    for (i = 0; i < bookCount; i++)
    {
        report[conditionGrade[i] - 1][sold[i]]++;

        if (sold[i] == 0)
        {
            grandTotal += computeResalePrice(i);
        }
    }

    printf("\n---------- STOCK VALUE REPORT ----------\n");

    printf("Total Books: %d\n", bookCount);

    printf("Available Books: ");
    for (i = 0; i < bookCount; i++)
    {
        if (sold[i] == 0)
        {
            printf("%d ", bookCode[i]);
        }
    }

    printf("\n");

    printf("\nCondition       Unsold       Sold\n");

    for (i = 0; i < 3; i++)
    {
        printf("%-16d %-12d %d\n",
               i + 1,
               report[i][0],
               report[i][1]);
    }

    printf("\nTotal Stock Value: %.2lf BDT\n", grandTotal);
}

// Saves all records to file
void saveToFile()
{
    FILE *fp;
    int i;

    fp = fopen("books.txt", "w");

    if (fp == NULL)
    {
        printf("\nCannot open file!\n");
        return;
    }

    for (i = 0; i < bookCount; i++)
    {
        fprintf(fp, "%d|%s|%d|%d|%.2lf|%d\n",
                bookCode[i],
                title[i],
                age[i],
                conditionGrade[i],
                originalPrice[i],
                sold[i]);
    }

    fclose(fp);

    printf("\nData saved successfully!\n");
}

// Loads records from file
void loadFromFile()
{
    FILE *fp;

    fp = fopen("books.txt", "r");

    bookCount = 0;

    if (fp == NULL)
    {
        return;
    }

    while (bookCount < MAX &&
           fscanf(fp, "%d|%99[^|]|%d|%d|%lf|%d",
                  &bookCode[bookCount],
                  title[bookCount],
                  &age[bookCount],
                  &conditionGrade[bookCount],
                  &originalPrice[bookCount],
                  &sold[bookCount]) == 6)
    {
        bookCount++;
    }

    fclose(fp);
}
