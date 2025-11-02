#include <stdio.h>

char name[100];
char CNIC[20];
int product[4] = {1, 2, 3, 4};
int quantities[4] = {50, 10, 20, 8};
float prices[4] = {100, 200, 300, 150};
int cartcodes[100];
int cartQuantities[100];
int cartSize = 0;
int customers = 0;

void customerInfo() {
    printf("Please enter your name: ");
    fgets(name, 100, stdin);
    for (int i = 0; i < 100; i++) {
        if (name[i] == '\n') {
            name[i] = '\0';
            break;
        }
        if (name[i] == '\0') {
            break;
        }
    }
    printf("Please enter your CNIC number: ");
    fgets(CNIC, 20, stdin);
    for (int i = 0; i < 20; i++) {
        if (CNIC[i] == '\n') {
            CNIC[i] = '\0';
            break;
        }
        if (CNIC[i] == '\0') {
            break;
        }
    }
    customers = 1;
    printf("Thank you for providing your information.\n");
}           
        
void displayInventory() {
    printf("\nCurrent Inventory:\n");
    printf("Product Code\tQuantity in Stock\tPrice per Product\n");
    for (int i = 0; i < 4; i++) {
        printf("%d\t\t%d\t\t\t%.2f\n", product[i], quantities[i], prices[i]);
    }
}

void addToCart() {
    if (!customers) {
        printf("Please enter customer information first.\n");
        return;
    }
    int code, qty;
    printf("Enter product code to add to cart: ");
    scanf("%d", &code);
    int index = -1;
    for (int i = 0; i < 4; i++) {
        if (product[i] == code) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Invalid product code.\n");
        return;
    }
    printf("Enter quantity: ");
    scanf("%d", &qty);
    if (qty > quantities[index]) {
        printf("Not enough stock. Available: %d\n", quantities[index]);
        return;
    }
    cartcodes[cartSize] = code;
    cartQuantities[cartSize] = qty;
    cartSize++;
    quantities[index] -= qty;
    printf("Item added to cart successfully.\n");
}

void displayTotalBill() {
    if (cartSize == 0) {
        printf("Your cart is empty.\n");
        return;
    }
    float total = 0;
    printf("\nItems in Cart:\n");
    printf("Product Code\tQuantity\tPrice\tTotal\n");
    for (int i = 0; i < cartSize; i++) {
        int code = cartcodes[i];
        int qty = cartQuantities[i];
        float price = 0;
        for (int j = 0; j < 4; j++) {
            if (product[j] == code) {
                price = prices[j];
                break;
            }
        }
        float itemTotal = qty * price;
        total += itemTotal;
        printf("%d\t\t%d\t\t%.2f\t%.2f\n", code, qty, price, itemTotal);
    }
    printf("Total Bill: %.2f\n", total);
}

void showInvoice() {
    if (!customers) {
        printf("Please enter customer information first.\n");
        return;
    }
    if (cartSize == 0) {
        printf("Your cart is empty.\n");
        return;
    }
    float total = 0;
    for (int i = 0; i < cartSize; i++) {
        int code = cartcodes[i];
        int qty = cartQuantities[i];
        for (int j = 0; j < 4; j++) {
            if (product[j] == code) {
                total += qty * prices[j];
                break;
            }
        }
    }
    printf("\nInvoice\n");
    printf("Customer Name: %s\n", name);
    printf("Customer CNIC: %s\n", CNIC);
    printf("Items Purchased:\n");
    printf("Product Code\tQuantity\tPrice\tTotal\n");
    for (int i = 0; i < cartSize; i++) {
        int code = cartcodes[i];
        int qty = cartQuantities[i];
        float price = 0;
        for (int j = 0; j < 4; j++) {
            if (product[j] == code) {
                price = prices[j];
                break;
            }
        }
        float itemTotal = qty * price;
        printf("%d\t\t%d\t\t%.2f\t%.2f\n", code, qty, price, itemTotal);
    }
    printf("Total Bill: %.2f\n", total);
    char promo[20];
    printf("Do you have a promocode? (Enter 'Eid2025' for 25%% discount, or 'no'): ");
    scanf("%s", promo);
    int match = 1;
    for (int i = 0; i < 7; i++) {
        if (promo[i] != "Eid2025"[i]) {
            match = 0;
            break;
        }
    }
    if (match) {
        float discount = total * 0.25;
        float final = total - discount;
        printf("Discount Applied: %.2f\n", discount);
        printf("Final Bill: %.2f\n", final);
    } else {
        printf("No discount applied.\n");
        printf("Final Bill: %.2f\n", total);
    }
    cartSize = 0;
}

int main() {
    int choice;
    do {
        printf("\nSupermarket Inventory Management System\n");
        printf("1. Enter Customer Information\n");
        printf("2. Display Inventory\n");
        printf("3. Add Item to Cart\n");
        printf("4. Display Total Bill\n");
        printf("5. Show Invoice\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        while (getchar() != '\n');
        switch (choice) {
            case 1:
                customerInfo();
                break;
            case 2:
                displayInventory();
                break;
            case 3:
                addToCart();
                break;
            case 4:
                displayTotalBill();
                break;
            case 5:
                showInvoice();
                break;
            case 6:
                printf("Thank you for using our system!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    return 0;
}
