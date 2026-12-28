# Second-Hand Book Exchange

Course: CSE115L  
Section: 7  
Semester: Fall 2026  
Version: 6

## 1. Project Description

This project is a simple information management system written in C. It helps users manage and sell second-hand books.

The system allows users to add new books, calculate fair resale prices, record book sales, search for books by ID or title, update or delete book records, and generate stock value reports.

In Version 6, the project uses structures, nested structures, arrays of structures, structures as function parameters, and recursion to organize and manage book records efficiently.

The program also uses file handling to save and load book information, ensuring data persistence between program executions.

## 2. Main Menu Features

The program provides 11 menu options:

List a Book: Allows users to enter a new book's code, title, original price, age, condition grade (1–3), and added date. It validates the entered information and prevents duplicate book codes and titles.


Quote a Resale Price: Calculates the resale price of a book based on its age and condition grade and displays complete book information.


Record a Sale: Marks a book as sold and prevents the same book from being sold twice.


Search by Title: Searches for books using their complete or partial titles.


Stock Value Report: Displays the total number of books, condition-wise sold and unsold book counts, available book codes, and total stock value.


Save & Load: Saves all book records to books.txt and loads previously saved records.


Search by Book Code: Searches for a specific book using its book code through recursive binary search.


Update Book: Allows users to update the original price, age, condition grade, and title of an existing book.


Delete Book: Deletes a selected book record from the inventory.


List All Books: Displays all books currently stored in the system.


Exit: Saves the current book records, displays a thank-you message, and terminates the program.


## 3. Resale Price Calculation

The resale price is calculated based on the book's age and condition grade.

### Age-Based Price Calculation

If the book's age is greater than 6 years, 5% of the original price is considered.
If the book's age is between 0 and 6 years, the price decreases by 15% for each year.


### Condition Factors

| Condition Grade | Condition | Factor |
|---|---|---:|
| 1 | Excellent | 1.00 |
| 2 | Good | 0.80 |
| 3 | Poor | 0.60 |

Final Resale Price = Age-Based Price × Condition Factor

## 4. Group Members and Responsibilities

### Member 1 – Main Menu & Program Interface

ID: 2632010  
Name: MD HABIB SHARKAR  
Student 1

Assigned Features:
Main Function (main)
Display Banner
Display Menu
Menu Choice Control
Switch-Case Implementation
Program Navigation
Function Integration


END 1

### Member 2 – Book Management

ID: 2632316  
Name: Abdul Aziz Al Akib  
Student 2

Assigned Features:
Add New Book
Book Information Input
Display Book Information
Display All Books
Book ID and Title Management
Age Validation
Condition Grade Validation
Update Book Information
Delete Book Records
Book Record Management Using Structures


END 2

### Member 3 – Search, Price Calculation & Reports

ID: 2632016  
Name: MUBTASIM BORHAN BONDHAN  
Student 3

Assigned Features:
Search Book by ID
Search Book by Title
Insertion Sort by Book ID
Recursive Binary Search
Condition Factor Calculation
Resale Price Calculation
Record a Sale
Stock Value Report
Two-Dimensional Array for Stock Report


END 3

### Member 4 – File Handling & Data Persistence

ID: 2632474  
Name: Kazi Rejuyan Ahammed  
Student 4

Assigned Features:
Save Data to File
Load Data from File
File Handling Using fopen(), fscanf(), fprintf(), and fclose()
Reading and Writing Complete Book Records
Saving Book Information in books.txt
Data Persistence Between Program Executions
Loading and Sorting Previously Saved Records


END 4

## 5. Version 6 – Technical Implementation

The following C programming concepts are implemented in Version 6:

**Structures (struct):** The Book structure stores all information related to an individual book in one record.


Nested Structures: The Date structure is included inside the Book structure to store the book's added date.


Array of Structures: An array named books[MAX] stores multiple book records.


Structures as Function Parameters: Functions receive complete book records or pointers to book records.


Structures as Return Values: The resale price function receives a complete Book structure and returns the calculated price.


Recursion: Recursive binary search is implemented to search for books by their IDs.


Sorting: Insertion sort is used to arrange book records according to their book codes before binary searching.


Two-Dimensional Array: A two-dimensional array is used in the stock report to count sold and unsold books according to their condition grades.


File Handling: Book records are saved to and loaded from books.txt using standard C file handling functions.


Data Persistence: Previously saved book records remain available when the program runs again.


## 6. Technologies Used

Programming Language: C
Header Files: stdio.h, string.h
Data Organization: Structures and Arrays of Structures
Searching Algorithm: Recursive Binary Search
Sorting Algorithm: Insertion Sort
File Handling: Text File (books.txt)


## 7. Project Storage

The program uses the following file:

books.txt – Stores all book records, including book code, title, age, condition grade, original price, sold status, and added date.


Maximum Book Capacity: 100 records.

---

Project Name: Second-Hand Book Exchange  
Course: CSE115L  
Section: 7  
Version: 6
