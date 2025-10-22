#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char title[50];
    char author[50];
    int quantity;
} Book;

void addBook();
void displayBooks();
void searchBook();
void deleteBook();
void issueBook();

int main() {
    int choice;
    while (1) {
        printf("\n===== Library Management System =====\n");
        printf("1. Add Book\n");
        printf("2. Display All Books\n");
        printf("3. Search Book\n");
        printf("4. Issue Book\n");
        printf("5. Delete Book\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: issueBook(); break;
            case 5: deleteBook(); break;
            case 6: exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

// Function to add a book to file
void addBook() {
    FILE *fp = fopen("library.dat", "ab");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }
    Book b;
    printf("Enter Book ID: ");
    scanf("%d", &b.id);
    getchar();
    printf("Enter Book Title: ");
    fgets(b.title, 50, stdin);
    b.title[strcspn(b.title, "\n")] = '\0';
    printf("Enter Author: ");
    fgets(b.author, 50, stdin);
    b.author[strcspn(b.author, "\n")] = '\0';
    printf("Enter Quantity: ");
    scanf("%d", &b.quantity);
    fwrite(&b, sizeof(Book), 1, fp);
    fclose(fp);
    printf("Book added successfully!\n");
}

// Function to display all books
void displayBooks() {
    FILE *fp = fopen("library.dat", "rb");
    if (!fp) {
        printf("No books found.\n");
        return;
    }
    Book b;
    printf("\n%-5s %-20s %-20s %-10s\n", "ID", "Title", "Author", "Qty");
    printf("---------------------------------------------------------\n");
    while (fread(&b, sizeof(Book), 1, fp)) {
        printf("%-5d %-20s %-20s %-10d\n", b.id, b.title, b.author, b.quantity);
    }
    fclose(fp);
}

// Function to search a book by ID
void searchBook() {
    FILE *fp = fopen("library.dat", "rb");
    if (!fp) {
        printf("File not found!\n");
        return;
    }
    int id, found = 0;
    printf("Enter Book ID to search: ");
    scanf("%d", &id);
    Book b;
    while (fread(&b, sizeof(Book), 1, fp)) {
        if (b.id == id) {
            printf("\nBook Found:\n");
            printf("ID: %d\nTitle: %s\nAuthor: %s\nQuantity: %d\n",
                   b.id, b.title, b.author, b.quantity);
            found = 1;
            break;
        }
    }
    if (!found) printf("Book not found!\n");
    fclose(fp);
}

// Function to issue (borrow) a book
void issueBook() {
    FILE *fp = fopen("library.dat", "rb+");
    if (!fp) {
        printf("File not found!\n");
        return;
    }
    int id, found = 0;
    Book b;
    printf("Enter Book ID to issue: ");
    scanf("%d", &id);
    while (fread(&b, sizeof(Book), 1, fp)) {
        if (b.id == id) {
            if (b.quantity > 0) {
                b.quantity--;
                fseek(fp, -sizeof(Book), SEEK_CUR);
                fwrite(&b, sizeof(Book), 1, fp);
                printf("Book issued successfully!\n");
            } else {
                printf("Sorry, book out of stock!\n");
            }
            found = 1;
            break;
        }
    }
    if (!found) printf("Book not found!\n");
    fclose(fp);
}

// Function to delete a book by ID
void deleteBook() {
    FILE *fp = fopen("library.dat", "rb");
    FILE *temp = fopen("temp.dat", "wb");
    if (!fp || !temp) {
        printf("Error opening file!\n");
        return;
    }
    int id, found = 0;
    Book b;
    printf("Enter Book ID to delete: ");
    scanf("%d", &id);
    while (fread(&b, sizeof(Book), 1, fp)) {
        if (b.id != id) fwrite(&b, sizeof(Book), 1, temp);
        else found = 1;
    }
    fclose(fp);
    fclose(temp);
    remove("library.dat");
    rename("temp.dat", "library.dat");
    if (found) printf("Book deleted successfully!\n");
    else printf("Book not found!\n");
}






      