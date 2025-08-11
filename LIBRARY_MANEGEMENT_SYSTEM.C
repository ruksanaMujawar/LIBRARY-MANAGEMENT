#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a book
struct Book {
    int bookID;
    char title[100];
    char author[100];
    int quantity;
};

// Function prototypes
void addBook();
void borrowBook();
void returnBook();
void displayBooks();
void searchBook();
void menu();

// Global array to store books
#define MAX_BOOKS 100
struct Book library[MAX_BOOKS];
int bookCount = 0;

int main() {
    int choice;

    while (1) {
        menu(); // Display the menu
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                borrowBook();
                break;
            case 3:
                returnBook();
                break;
            case 4:
                displayBooks();
                break;
            case 5:
                searchBook();
                break;
            case 6:
                printf("Exiting the system. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}

// Function to display the menu
void menu() {
    printf("\n===== Library Management System =====\n");
    printf("1. Add New Book\n");
    printf("2. Borrow Book\n");
    printf("3. Return Book\n");
    printf("4. Display All Books\n");
    printf("5. Search for a Book\n");
    printf("6. Exit\n");
}

// Function to add a new book to the library
void addBook() {
    if (bookCount >= MAX_BOOKS) {
        printf("Library is full, cannot add more books!\n");
        return;
    }

    struct Book newBook;

    printf("Enter Book ID: ");
    scanf("%d", &newBook.bookID);
    getchar(); // To consume the newline character
    printf("Enter Book Title: ");
    fgets(newBook.title, sizeof(newBook.title), stdin);
    newBook.title[strcspn(newBook.title, "\n")] = 0;  // Remove newline character
    printf("Enter Author Name: ");
    fgets(newBook.author, sizeof(newBook.author), stdin);
    newBook.author[strcspn(newBook.author, "\n")] = 0;  // Remove newline character
    printf("Enter Quantity: ");
    scanf("%d", &newBook.quantity);

    library[bookCount++] = newBook;
    printf("Book added successfully!\n");
}

// Function to borrow a book
void borrowBook() {
    int bookID, found = 0;

    printf("Enter Book ID to borrow: ");
    scanf("%d", &bookID);

    for (int i = 0; i < bookCount; i++) {
        if (library[i].bookID == bookID) {
            found = 1;
            if (library[i].quantity > 0) {
                library[i].quantity--;
                printf("You have successfully borrowed the book: '%s' by %s\n", library[i].title, library[i].author);
            } else {
                printf("Sorry, this book is currently unavailable.\n");
            }
            break;
        }
    }

    if (!found) {
        printf("Book ID not found!\n");
    }
}

// Function to return a borrowed book
void returnBook() {
    int bookID, found = 0;

    printf("Enter Book ID to return: ");
    scanf("%d", &bookID);

    for (int i = 0; i < bookCount; i++) {
        if (library[i].bookID == bookID) {
            found = 1;
            library[i].quantity++;
            printf("You have successfully returned the book: '%s' by %s\n", library[i].title, library[i].author);
            break;
        }
    }

    if (!found) {
        printf("Book ID not found!\n");
    }
}

// Function to display all books in the library
void displayBooks() {
    if (bookCount == 0) {
        printf("No books available in the library.\n");
        return;
    }

    printf("\n==== All Books in the Library ====\n");
    for (int i = 0; i < bookCount; i++) {
        printf("Book ID: %d\n", library[i].bookID);
        printf("Title: %s\n", library[i].title);
        printf("Author: %s\n", library[i].author);
        printf("Quantity: %d\n", library[i].quantity);
        printf("-------------------------------\n");
    }
}

// Function to search for a book by its title or author
void searchBook() {
    char query[100];
    int found = 0;

    getchar(); // To consume the newline character left by previous input
    printf("Enter book title or author to search: ");
    fgets(query, sizeof(query), stdin);
    query[strcspn(query, "\n")] = 0; // Remove the newline character

    for (int i = 0; i < bookCount; i++) {
        if (strstr(library[i].title, query) != NULL || strstr(library[i].author, query) != NULL) {
            printf("\nBook found!\n");
            printf("Book ID: %d\n", library[i].bookID);
            printf("Title: %s\n", library[i].title);
            printf("Author: %s\n", library[i].author);
            printf("Quantity: %d\n", library[i].quantity);
            found = 1;
        }
    }

    if (!found) {
        printf("No book found with the given search criteria.\n");
    }
}

