#include <stdio.h>
#include <string.h>

void reverseString(char str[]);
char toggleBits(char ch);
void encodeMessage(char message[]);
void decodeMessage(char message[]);

int main() {
    int choice;
    char message[500];   

    printf("-----------------------------\n");
    printf("TRANZUM COURIER SERVICE (TCS)\n");
    printf("MESSAGE SECURITY TOOL\n");
    printf("-----------------------------\n");

    do {
        printf("\nMenu:\n");
        printf("1. Encode Message\n");
        printf("2. Decode Message\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); 

        switch (choice) {
            case 1:
                printf("\nMessage Encoder\nEnter normal text message: ");
                fgets(message, sizeof(message), stdin);
                message[strcspn(message, "\n")] = '\0';
                encodeMessage(message);
                break;

            case 2:
                printf("\nMessage Decoder\nEnter encoded message: ");
                fgets(message, sizeof(message), stdin);
                message[strcspn(message, "\n")] = '\0';
                decodeMessage(message);
                break;

            case 3:
                printf("\nExiting the system. Thank you!\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 3);

    return 0;
}

void reverseString(char str[]) {
    int length = strlen(str);
    int start = 0, end = length - 1;
    char temp;

    while (start < end) {
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

char toggleBits(char ch) {
    ch = ch ^ (1 << 1);  
    ch = ch ^ (1 << 4);  
    return ch;
}

void encodeMessage(char message[]) {
    printf("\n--- Encoding Process ---\n");
    printf("Original Message: %s\n", message);

    reverseString(message);
    printf("After Reversal: %s\n", message);

    printf("Toggling Bits (2nd and 5th) of each character.\n");
    for (int i = 0; i < strlen(message); i++) {
        message[i] = toggleBits(message[i]);
    }

    printf("Encoded Message: %s\n", message);
    printf("Message Encoded Successfully!\n");
}

void decodeMessage(char message[]) {
    printf("\n--- Decoding Process ---\n");
    printf("Encoded Message: %s\n", message);

    printf("Untoggling Bits (2nd and 5th) of each character.\n");
    for (int i = 0; i < strlen(message); i++) {
        message[i] = toggleBits(message[i]);
    }

    printf("After Untoggling Bits: %s\n", message);

    reverseString(message);
    printf("Decoded Message: %s\n", message);
    printf("Message Decoded Successfully!\n");
}
