#include <stdio.h>

#define MAX_PRODUCTS 4
#define MAX_CART 10

void customerInfo(char name[], char cnic[]);
void displayInventory(int codes[], int stock[], int price[], int count);
void addToCart(int codes[], int stock[], int price[], int cartCodes[], int cartQty[], int *cartCount, int count);
void updateInventory(int codes[], int stock[], int cartCodes[], int cartQty[], int cartCount, int count);
float displayTotalBill(int cartCodes[], int cartQty[], int price[], int count);
void showInvoice(char name[], char cnic[], float total, float discountedTotal);

int main() {
    int codes[MAX_PRODUCTS] = {1, 2, 3, 4};
    int stock[MAX_PRODUCTS] = {50, 10, 20, 8};
    int price[MAX_PRODUCTS] = {100, 200, 300, 150};

    int cartCodes[MAX_CART];
    int cartQty[MAX_CART];
    int cartCount = 0;

    char name[50], cnic[20];
    float total = 0, discountedTotal = 0;
    int choice;
    int customerEntered = 0;

    do {
        printf("\n===== Supermarket Inventory System =====\n");
        printf("1. Enter Customer Information\n");
        printf("2. Display Inventory\n");
        printf("3. Add Item to Cart\n");
        printf("4. Display Total Bill\n");
        printf("5. Show Invoice\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                customerInfo(name, cnic);
                customerEntered = 1;
                break;
            case 2:
                displayInventory(codes, stock, price, MAX_PRODUCTS);
                break;
            case 3:
                if (!customerEntered) {
                    printf("Please enter customer information first.\n");
                } else {
                    addToCart(codes, stock, price, cartCodes, cartQty, &cartCount, MAX_PRODUCTS);
                }
                break;
            case 4:
                if (cartCount == 0) {
                    printf("Your cart is empty!\n");
                } else {
                    total = displayTotalBill(cartCodes, cartQty, price, MAX_PRODUCTS);
                    char promo[20];
                    printf("Do you have a promo code? (Enter code or 'no'): ");
                    scanf("%s", promo);

                    int i, flag = 0;
                    char code[] = "Eid2025";
                    for (i = 0; code[i] != '\0' && promo[i] != '\0'; i++) {
                        if (code[i] != promo[i]) {
                            flag = 1;
                            break;
                        }
                    }
                    if (code[i] != '\0' || promo[i] != '\0') flag = 1;

                    if (flag == 0) {
                        discountedTotal = total * 0.75;
                        printf("Promo applied! 25%% discount applied.\n");
                    } else {
                        discountedTotal = total;
                        printf("Invalid or no promo code. No discount applied.\n");
                    }

                    updateInventory(codes, stock, cartCodes, cartQty, cartCount, MAX_PRODUCTS);
                }
                break;
            case 5:
                if (customerEntered && total > 0) {
                    showInvoice(name, cnic, total, discountedTotal);
                } else {
                    printf("No completed order to show invoice.\n");
                }
                break;
            case 6:
                printf("Exiting system. Thank you!\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 6);

    return 0;
}

void customerInfo(char name[], char cnic[]) {
    printf("Enter customer name: ");
    getchar();
    fgets(name, 50, stdin);
    for (int i = 0; i < 50; i++) {
        if (name[i] == '\n') {
            name[i] = '\0';
            break;
        }
    }
    printf("Enter CNIC number: ");
    scanf("%s", cnic);
}

void displayInventory(int codes[], int stock[], int price[], int count) {
    printf("\nCode\tStock\tPrice\n");
    for (int i = 0; i < count; i++) {
        printf("00%d\t%d\t%d\n", codes[i], stock[i], price[i]);
    }
}

void addToCart(int codes[], int stock[], int price[], int cartCodes[], int cartQty[], int *cartCount, int count) {
    int code, qty, found = -1;
    printf("Enter product code: ");
    scanf("%d", &code);

    for (int i = 0; i < count; i++) {
        if (codes[i] == code) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Invalid product code.\n");
        return;
    }

    printf("Enter quantity: ");
    scanf("%d", &qty);

    if (qty > stock[found]) {
        printf("Not enough stock! Only %d available.\n", stock[found]);
        return;
    }

    cartCodes[*cartCount] = code;
    cartQty[*cartCount] = qty;
    (*cartCount)++;

    printf("Item added to cart.\n");
}

void updateInventory(int codes[], int stock[], int cartCodes[], int cartQty[], int cartCount, int count) {
    for (int i = 0; i < cartCount; i++) {
        for (int j = 0; j < count; j++) {
            if (cartCodes[i] == codes[j]) {
                stock[j] -= cartQty[i];
            }
        }
    }
}

float displayTotalBill(int cartCodes[], int cartQty[], int price[], int count) {
    float total = 0;
    printf("\nCode\tQty\tPrice\tSubtotal\n");
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < count; j++) {
            if (cartCodes[i] == j + 1) {
                float sub = cartQty[i] * price[j];
                printf("00%d\t%d\t%d\t%.2f\n", cartCodes[i], cartQty[i], price[j], sub);
                total += sub;
            }
        }
    }
    printf("Total Bill: %.2f\n", total);
    return total;
}

void showInvoice(char name[], char cnic[], float total, float discountedTotal) {
    printf("\n===== CUSTOMER INVOICE =====\n");
    printf("Name: %s\n", name);
    printf("CNIC: %s\n", cnic);
    printf("Total Bill (without discount): %.2f\n", total);
    printf("Final Bill (after discount if any): %.2f\n", discountedTotal);
}
