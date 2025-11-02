#include <stdio.h>

int isbns[100];
char titles[100][50];
float prices[100];
int qty[100];
int numBooks = 0;
int choice;


int findBook(int isbn, int isbns[], int numBooks) {
    for (int i = 0; i < numBooks; i++) {
        if (isbns[i] == isbn) {
            return i;
        }
    }
    return -1;
}

void addNewBook(int isbns[], char titles[][50], float prices[], int qty[], int *numBooks) {
    if (*numBooks >= 100) {
        printf("Inventory is full. Cannot add more books.\n");
        return;
    }

    int newIsbn;
    printf("Enter ISBN: ");
    scanf("%d", &newIsbn);

    if (findBook(newIsbn, isbns, *numBooks) != -1) {
        printf("This ISBN already exists. \n");
        return;
    }

    while (getchar() != '\n');

    isbns[*numBooks] = newIsbn;
    
    printf("Enter title: ");
    fgets(titles[*numBooks], 50, stdin);
    for (int i = 0; i < 50; i++) {
        if (titles[*numBooks][i] == '\n') {
            titles[*numBooks][i] = '\0';
            break;
        }
        if (titles[*numBooks][i] == '\0') {
            break;
        }
    }
    
    printf("Enter price: ");
    scanf("%f", &prices[*numBooks]);
    
    printf("Enter quantity: ");
    scanf("%d", &qty[*numBooks]);

    (*numBooks)++;
    printf("Book added successfully.\n");
}

void processSale(int isbns[], char titles[][50], float prices[], int qty[], int numBooks) {
    if (numBooks == 0) {
        printf("No books in inventory.\n");
        return;
    }

    int isbn, quantity;
    printf("Enter ISBN of book being sold: ");
    scanf("%d", &isbn);

    int index = findBook(isbn, isbns, numBooks);
    if (index == -1) {
        printf("Book not found.\n");
        return;
    }

    printf("Enter number of copies sold: ");
    scanf("%d", &quantity);

    if (quantity > qty[index]) {
        printf("Insufficient stock. Only %d copies available.\n", qty[index]);
        return;
    }

    qty[index] -= quantity;
    printf("Sale processed successfully. Remaining quantity: %d\n", qty[index]);
}

void LowStock(int isbns[], char titles[][50], float prices[], int qty[], int numBooks) {
    int found = 0;
    printf("\nLow Stock Report (Quantity < 5):\n");
    printf("%-15s %-50s %-10s %-10s\n", "ISBN", "Title", "Price", "Quantity");
    printf("--------------------------------------------------------------------------------\n");

    for (int i = 0; i < numBooks; i++) {
        if (qty[i] < 5) {
            printf("%-15d %-50s %-10.2f %-10d\n", isbns[i], titles[i], prices[i], qty[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("No books are running low on stock.\n");
    }
}

int main() {
    do {
        printf("\nLiberty Books Inventory Management System\n");
        printf("1. Add New Book\n");
        printf("2. Process a Sale\n");
        printf("3. Generate Low-Stock Report\n");
        printf("4. Exit\n");
        printf("Enter your choice (1-4): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addNewBook(isbns, titles, prices, qty, &numBooks);
                break;
            case 2:
                processSale(isbns, titles, prices, qty, numBooks);
                break;
            case 3:
                LowStock(isbns, titles, prices, qty, numBooks);
                break;
            case 4:
                printf("Thank you for using Liberty Books Inventory Management System!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

