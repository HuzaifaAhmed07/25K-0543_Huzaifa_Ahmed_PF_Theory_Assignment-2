#include <stdio.h>

void encodeMessage(char message[]);
void decodeMessage(char message[]);
void reverseString(char str[]);
int length(char str[]);

int main() {
    char message[200];
    int choice;

    while (1) {
        printf("\n--- TCS Secure Message Tool ---\n");
        printf("1. Encode Message\n");
        printf("2. Decode Message\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                printf("Enter message to encode: ");
                gets(message);
                encodeMessage(message);
                break;
            case 2:
                printf("Enter message to decode: ");
                gets(message);
                decodeMessage(message);
                break;
            case 3:
                return 0;
            default:
                printf("Invalid choice\n");
        }
    }
}

void encodeMessage(char message[]) {
    int i;
    reverseString(message);
    for (i = 0; message[i] != '\0'; i++) {
        message[i] ^= (1 << 1);
        message[i] ^= (1 << 4);
    }
    printf("Encoded Message: %s\n", message);
}

void decodeMessage(char message[]) {
    int i;
    for (i = 0; message[i] != '\0'; i++) {
        message[i] ^= (1 << 1);
        message[i] ^= (1 << 4);
    }
    reverseString(message);
    printf("Decoded Message: %s\n", message);
}

void reverseString(char str[]) {
    int i, j;
    char temp;
    int len = length(str);
    for (i = 0, j = len - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

int length(char str[]) {
    int len = 0;
    while (str[len] != '\0')
        len++;
    return len;
}
