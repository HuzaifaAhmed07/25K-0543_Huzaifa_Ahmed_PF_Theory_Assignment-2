#include <stdio.h>

#define MAX_BOOKS 100

void addBook(int isbns[], char titles[][50], float prices[], int quantities[], int *count);
void processSale(int isbns[], int quantities[], int count);
void generateLowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int count);
void removeNewline(char str[]);

int main() {
    int isbns[MAX_BOOKS];
    char titles[MAX_BOOKS][50];
    float prices[MAX_BOOKS];
    int quantities[MAX_BOOKS];
    int count = 0;
    int choice;

    do {
        printf("\n===== Liberty Books Inventory System =====\n");
        printf("1. Add New Book\n");
        printf("2. Process a Sale\n");
        printf("3. Generate Low-Stock Report\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addBook(isbns, titles, prices, quantities, &count);
                break;
            case 2:
                processSale(isbns, quantities, count);
                break;
            case 3:
                generateLowStockReport(isbns, titles, prices, quantities, count);
                break;
            case 4:
                printf("Exiting program... Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

void removeNewline(char str[]) {
    for (int i = 0; i < 50; i++) {
        if (str[i] == '\n') {
            str[i] = '\0';
            break;
        }
    }
}

void addBook(int isbns[], char titles[][50], float prices[], int quantities[], int *count) {
    if (*count >= MAX_BOOKS) {
        printf("Error: Inventory full. Cannot add more books.\n");
        return;
    }

    int newISBN;
    printf("Enter ISBN: ");
    scanf("%d", &newISBN);

    for (int i = 0; i < *count; i++) {
        if (isbns[i] == newISBN) {
            printf("Error: A book with this ISBN already exists!\n");
            return;
        }
    }

    isbns[*count] = newISBN;

    printf("Enter Title: ");
    getchar();
    fgets(titles[*count], 50, stdin);
    removeNewline(titles[*count]);

    printf("Enter Price: ");
    scanf("%f", &prices[*count]);
    printf("Enter Quantity: ");
    scanf("%d", &quantities[*count]);

    (*count)++;
    printf("Book added successfully!\n");
}

void processSale(int isbns[], int quantities[], int count) {
    if (count == 0) {
        printf("No books in inventory.\n");
        return;
    }

    int saleISBN, copies;
    printf("Enter ISBN of the book sold: ");
    scanf("%d", &saleISBN);

    int found = -1;
    for (int i = 0; i < count; i++) {
        if (isbns[i] == saleISBN) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Error: Book not found!\n");
        return;
    }

    printf("Enter number of copies sold: ");
    scanf("%d", &copies);

    if (quantities[found] < copies) {
        printf("Error: Not enough stock! Only %d copies available.\n", quantities[found]);
    } else {
        quantities[found] -= copies;
        printf("Sale processed successfully. Remaining stock: %d\n", quantities[found]);
    }
}

void generateLowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int count) {
    int found = 0;
    printf("\n===== Low Stock Report (Less than 5) =====\n");
    for (int i = 0; i < count; i++) {
        if (quantities[i] < 5) {
            printf("ISBN: %d | Title: %s | Price: %.2f | Quantity: %d\n",
                   isbns[i], titles[i], prices[i], quantities[i]);
            found = 1;
        }
    }
    if (!found)
        printf("All books have sufficient stock.\n");
}
