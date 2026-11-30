#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void printBinary(uint32_t value, int bits)
{
    for (int i = bits - 1; i >= 0; i--) {
        printf("%u", (value >> i) & 1U);
    }
}

int validBinary(char str[], int bits)
{
    if ((int)strlen(str) != bits) {
        return 0;
    }

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != '0' && str[i] != '1') {
            return 0;
        }
    }

    return 1;
}

int validHex(char str[], int bits)
{
    int requiredDigits = bits / 4;

    if ((int)strlen(str) != requiredDigits) {
        return 0;
    }

    for (int i = 0; str[i] != '\0'; i++) {
        if (!isxdigit((unsigned char)str[i])) {
            return 0;
        }
    }

    return 1;
}

uint32_t binaryToDecimal(char str[])
{
    uint32_t value = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        value = value * 2 + (str[i] - '0');
    }

    return value;
}

uint32_t onesComplementAdd(uint32_t a, uint32_t b, int bits)
{
    uint64_t mask = ((uint64_t)1 << bits) - 1;
    uint64_t sum = (uint64_t)a + b;

    while (sum > mask) {
        sum = (sum & mask) + (sum >> bits);
    }

    return (uint32_t)(sum & mask);
}

uint32_t readWord(int choice, int bits, char message[])
{
    char input[65];

    while (1) {
        printf("%s", message);
        scanf("%64s", input);

        if (choice == 1) {
            if (validBinary(input, bits)) {
                printf("Valid data word.\n");
                return binaryToDecimal(input);
            }
            printf("Invalid input! Enter exactly %d binary bits.\n", bits);
        } else {
            if (validHex(input, bits)) {
                printf("Valid data word.\n");
                return (uint32_t)strtoul(input, NULL, 16);
            }
            printf("Invalid input! Enter exactly %d hexadecimal digits.\n",
                   bits / 4);
        }
    }
}

int main(void)
{
    int bits;
    int choice;
    int n;
    uint32_t senderData[32];
    uint32_t receiverData[32];

    printf("============================================\n");
    printf("   INTERNET CHECKSUM PROGRAM\n");
    printf("============================================\n");

    printf("\nEnter checksum length (4, 8 or 16 bits): ");
    scanf("%d", &bits);

    if (bits != 4 && bits != 8 && bits != 16) {
        printf("Invalid checksum length!\n");
        printf("Checksum length must be 4, 8 or 16 bits.\n");
        return 0;
    }

    printf("Checksum Length Validation: VALID\n");
    uint32_t mask = (uint32_t)(((uint64_t)1 << bits) - 1);

    printf("\nSelect input format:\n");
    printf("1. Binary\n");
    printf("2. Hexadecimal\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice != 1 && choice != 2) {
        printf("Invalid choice.\n");
        return 0;
    }

    printf("\nEnter number of data words: ");
    scanf("%d", &n);

    if (n <= 0 || n > 32) {
        printf("Invalid number of data words.\n");
        return 0;
    }

    printf("\n============================================\n");
    printf("      SENDER SIDE\n");
    printf("============================================\n");
    printf("\nEnter Sender Data Words\n");

    for (int i = 0; i < n; i++) {
        char message[50];
        sprintf(message, "Enter Data Word %d: ", i + 1);
        senderData[i] = readWord(choice, bits, message);
    }

    printf("\nData Word Validation: ALL VALID\n");
    printf("\nSender Data Words:\n");
    for (int i = 0; i < n; i++) {
        printf("Data Word %d = ", i + 1);
        printBinary(senderData[i], bits);
        printf("\n");
    }

    uint32_t senderSum = 0;
    printf("\n--------------------------------------------\n");
    printf("CALCULATED SUM AND WRAPPED SUM\n");
    printf("--------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        uint64_t normalSum = (uint64_t)senderSum + senderData[i];

        printf("\nStep %d\n", i + 1);
        printf("Previous Sum : ");
        printBinary(senderSum, bits);
        printf("\nData Word   : ");
        printBinary(senderData[i], bits);
        printf("\nCalculated Sum = %llu\n", (unsigned long long)normalSum);

        senderSum = onesComplementAdd(senderSum, senderData[i], bits);
        printf("Wrapped Sum  : ");
        printBinary(senderSum, bits);
        printf("\n");
    }

    uint32_t checksum = (~senderSum) & mask;
    printf("\n--------------------------------------------\n");
    printf("Final Wrapped Sum : ");
    printBinary(senderSum, bits);
    printf("\nSender Checksum   : ");
    printBinary(checksum, bits);
    printf("\n");

    if (choice == 2) {
        printf("Checksum in HEX   : %0*X\n", bits / 4, checksum);
    }

    printf("\n============================================\n");
    printf("       RECEIVER SIDE\n");
    printf("============================================\n");
    printf("\nEnter the received data words.\n");
    printf("For NO ERROR, enter the same sender data.\n");
    printf("To test ERROR DETECTION, change one data word.\n\n");

    for (int i = 0; i < n; i++) {
        char message[60];
        sprintf(message, "Enter Received Data Word %d: ", i + 1);
        receiverData[i] = readWord(choice, bits, message);
    }

    printf("\nEnter Received Checksum\n");
    uint32_t receivedChecksum = readWord(choice, bits, "Checksum: ");
    printf("\nChecksum Length Validation: VALID\n");

    printf("\nReceiver Data Words:\n");
    for (int i = 0; i < n; i++) {
        printf("Received Data Word %d = ", i + 1);
        printBinary(receiverData[i], bits);
        printf("\n");
    }
    printf("Received Checksum = ");
    printBinary(receivedChecksum, bits);
    printf("\n");

    uint32_t receiverSum = 0;
    printf("\n--------------------------------------------\n");
    printf("RECEIVER CHECKSUM CALCULATION\n");
    printf("--------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        receiverSum = onesComplementAdd(receiverSum, receiverData[i], bits);
        printf("After Data Word %d : ", i + 1);
        printBinary(receiverSum, bits);
        printf("\n");
    }

    receiverSum = onesComplementAdd(receiverSum, receivedChecksum, bits);
    printf("\nAfter Adding Checksum : ");
    printBinary(receiverSum, bits);
    printf("\n");

    uint32_t receiverComplement = (~receiverSum) & mask;
    printf("1's Complement        : ");
    printBinary(receiverComplement, bits);
    printf("\n");

    printf("\n============================================\n");
    printf("       FINAL RESULT\n");
    printf("============================================\n");

    if (receiverSum == mask) {
        printf("Receiver Sum : ALL 1s\n");
        printf("Error Detection : NO ERROR DETECTED\n");
        printf("Decision : ACCEPT DATA\n");
        printf("\nAccepted Data Words:\n");
        for (int i = 0; i < n; i++) {
            printf("Data Word %d = ", i + 1);
            printBinary(receiverData[i], bits);
            printf("\n");
        }
    } else {
        printf("Receiver Sum : NOT ALL 1s\n");
        printf("Error Detection : ERROR DETECTED\n");
        printf("Decision : DISCARD DATA\n");
    }

    printf("\n============================================\n");
    return 0;
}
