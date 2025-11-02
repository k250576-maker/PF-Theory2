#include <stdio.h>

int stringLength(char str[]) {
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

void encodemsg(char msg[]) {
    int len = stringLength(msg);
    for (int i = 0; i < len / 2; i++) {
        char temp = msg[i];
        msg[i] = msg[len - 1 - i];
        msg[len - 1 - i] = temp;
    }
    for (int i = 0; i < len; i++) {
        msg[i] ^= (1 << 1) | (1 << 4);
    }
}

void decodemsg(char msg[]) {
    int len = stringLength(msg);
    for (int i = 0; i < len; i++) {
        msg[i] ^= (1 << 1) | (1 << 4);
    }
    for (int i = 0; i < len / 2; i++) {
        char temp = msg[i];
        msg[i] = msg[len - 1 - i];
        msg[len - 1 - i] = temp;
    }
}

int main() {
    int choice;
    char msg[1000];
    do {
        printf("\nTCS message Encoder/Decoder\n");
        printf("1. Encode message\n");
        printf("2. Decode message\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        while (getchar() != '\n');
        if (choice == 1 || choice == 2) {
            printf("Enter the msg: ");
            fgets(msg, 1000, stdin);
            for (int i = 0; i < 1000; i++) {
                if (msg[i] == '\n') {
                    msg[i] = '\0';
                    break;
                }
                if (msg[i] == '\0') {
                    break;
                }
            }
            if (choice == 1) {
                encodemsg(msg);
                printf("Encoded msg: %s\n", msg);
            } else {
                decodemsg(msg);
                printf("Decoded msg: %s\n", msg);
            }
        } else if (choice != 3) {
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 3);
    printf("Exiting program.\n");
    return 0;
}
