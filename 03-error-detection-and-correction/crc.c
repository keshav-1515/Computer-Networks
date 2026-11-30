#include <ctype.h>
#include <stdio.h>
#include <string.h>

int isBinary(const char str[])
{
    if (strlen(str) == 0) {
        return 0;
    }

    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != '0' && str[i] != '1') {
            return 0;
        }
    }

    return 1;
}

int validateGenerator(const char generator[])
{
    int len = strlen(generator);

    if (len < 2 || !isBinary(generator)) {
        return 0;
    }

    if (generator[0] != '1' || generator[len - 1] != '1') {
        return 0;
    }

    return 1;
}

void polyToBinary(const char poly[], char bin[])
{
    int powers[256] = {0};
    int maxPower = 0;
    int i = 0;
    int len = strlen(poly);

    while (i < len) {
        if (poly[i] == ' ' || poly[i] == '+') {
            i++;
            continue;
        }

        if (poly[i] == 'x' || poly[i] == 'X') {
            i++;
            if (poly[i] == '^') {
                i++;
                int power = 0;
                while (i < len && isdigit((unsigned char)poly[i])) {
                    power = power * 10 + (poly[i] - '0');
                    i++;
                }
                powers[power] = 1;
                if (power > maxPower) {
                    maxPower = power;
                }
            } else {
                powers[1] = 1;
                if (maxPower < 1) {
                    maxPower = 1;
                }
            }
        } else if (poly[i] == '1') {
            powers[0] = 1;
            i++;
        } else {
            i++;
        }
    }

    int index = 0;
    for (int p = maxPower; p >= 0; p--) {
        bin[index++] = powers[p] ? '1' : '0';
    }
    bin[index] = '\0';
}

void binaryToPoly(const char bin[], char poly[])
{
    int len = strlen(bin);
    int first = 1;
    poly[0] = '\0';

    for (int i = 0; i < len; i++) {
        if (bin[i] == '1') {
            int power = len - i - 1;
            char term[40];

            if (power == 0) {
                sprintf(term, first ? "1" : " + 1");
            } else if (power == 1) {
                sprintf(term, first ? "x" : " + x");
            } else {
                sprintf(term, first ? "x^%d" : " + x^%d", power);
            }

            strcat(poly, term);
            first = 0;
        }
    }

    if (first) {
        strcpy(poly, "0");
    }
}

void modulo2Divide(const char dividend[], const char divisor[], char remainder[])
{
    char temp[2048];
    strcpy(temp, dividend);

    int dividendLen = strlen(dividend);
    int divisorLen = strlen(divisor);

    for (int i = 0; i <= dividendLen - divisorLen; i++) {
        if (temp[i] == '1') {
            for (int j = 0; j < divisorLen; j++) {
                temp[i + j] = (temp[i + j] == divisor[j]) ? '0' : '1';
            }
        }
    }

    strcpy(remainder, temp + dividendLen - divisorLen + 1);
}

int isZeroRemainder(const char remainder[])
{
    for (int i = 0; remainder[i] != '\0'; i++) {
        if (remainder[i] != '0') {
            return 0;
        }
    }

    return 1;
}

int main(void)
{
    int inputType;
    int crcChoice;
    char dataBinary[512];
    char dataPolynomial[512];
    char generator[64];
    char generatorPolynomial[512];
    char crcName[20];
    char augmented[2048];
    char remainder[128];
    char codeword[2048];
    char received[2048];
    char receiverRemainder[128];
    char receiverData[512];
    char remainderPoly[512];
    char codewordPoly[1024];
    char receiverDataPoly[512];

    printf("====================================================\n");
    printf("      CRC ERROR DETECTION\n");
    printf("====================================================\n");
    printf("\nSelect Input Type\n");
    printf("1. Binary\n");
    printf("2. Polynomial\n");
    printf("\nEnter choice: ");
    scanf("%d", &inputType);

    if (inputType != 1 && inputType != 2) {
        printf("Invalid input type!\n");
        return 0;
    }

    printf("\nSelect Standard CRC Generator\n");
    printf("1. CRC-8\n");
    printf("2. CRC-10\n");
    printf("3. CRC-16\n");
    printf("4. CRC-32\n");
    printf("\nEnter choice: ");
    scanf("%d", &crcChoice);

    switch (crcChoice) {
    case 1:
        strcpy(crcName, "CRC-8");
        strcpy(generatorPolynomial, "x^8 + x^2 + x + 1");
        strcpy(generator, "100000111");
        break;
    case 2:
        strcpy(crcName, "CRC-10");
        strcpy(generatorPolynomial, "x^10 + x^9 + x^5 + x^4 + x^2 + 1");
        strcpy(generator, "11000110101");
        break;
    case 3:
        strcpy(crcName, "CRC-16");
        strcpy(generatorPolynomial, "x^16 + x^12 + x^5 + 1");
        strcpy(generator, "10001000000100001");
        break;
    case 4:
        strcpy(crcName, "CRC-32");
        strcpy(generatorPolynomial,
               "x^32 + x^26 + x^23 + x^22 + x^16 + "
               "x^12 + x^11 + x^10 + x^8 + x^7 + "
               "x^5 + x^4 + x^2 + x + 1");
        strcpy(generator, "100000100110000010001110110110111");
        break;
    default:
        printf("Invalid CRC choice!\n");
        return 0;
    }

    printf("\n====================================================\n");
    printf("   GENERATOR POLYNOMIAL VALIDATION\n");
    printf("====================================================\n");
    printf("Selected CRC        : %s\n", crcName);
    printf("Generator Polynomial : %s\n", generatorPolynomial);
    printf("Binary Generator    : %s\n", generator);

    if (!validateGenerator(generator)) {
        printf("Generator Validation : INVALID\n");
        return 0;
    }

    printf("Generator Validation : VALID\n");
    int degree = strlen(generator) - 1;
    printf("Generator Degree    : %d\n", degree);

    printf("\n====================================================\n");
    printf("      DATA WORD VALIDATION\n");
    printf("====================================================\n");

    if (inputType == 1) {
        printf("Enter Binary Data Word: ");
        scanf("%511s", dataBinary);
        if (!isBinary(dataBinary)) {
            printf("Data Word Validation : INVALID\n");
            return 0;
        }
        printf("Data Word Validation : VALID\n");
    } else {
        getchar();
        printf("Enter Data Polynomial D(x)\n");
        printf("Example: x^5 + x^2 + 1\n");
        printf("Enter: ");
        fgets(dataPolynomial, sizeof(dataPolynomial), stdin);
        dataPolynomial[strcspn(dataPolynomial, "\r\n")] = '\0';
        polyToBinary(dataPolynomial, dataBinary);
        if (!isBinary(dataBinary)) {
            printf("Data Word Validation : INVALID\n");
            return 0;
        }
        printf("Data Word Validation : VALID\n");
        printf("Converted Binary    : %s\n", dataBinary);
    }

    int dataLength = strlen(dataBinary);

    printf("\n====================================================\n");
    printf("        SENDER SIDE\n");
    printf("====================================================\n");
    if (inputType == 1) {
        printf("Original Data Word   : %s\n", dataBinary);
    } else {
        printf("Data Polynomial      : %s\n", dataPolynomial);
        printf("Binary Data Word     : %s\n", dataBinary);
    }

    strcpy(augmented, dataBinary);
    for (int i = 0; i < degree; i++) {
        strcat(augmented, "0");
    }

    printf("Augmented Data Word   : %s\n", augmented);
    printf("Zeros Appended       : %d\n", degree);

    modulo2Divide(augmented, generator, remainder);
    printf("CRC Remainder        : %s\n", remainder);

    strcpy(codeword, dataBinary);
    strcat(codeword, remainder);
    printf("Sender Codeword      : %s\n", codeword);

    if (inputType == 2) {
        binaryToPoly(remainder, remainderPoly);
        binaryToPoly(codeword, codewordPoly);
        printf("CRC Remainder Poly   : %s\n", remainderPoly);
        printf("Codeword Polynomial   : %s\n", codewordPoly);
    }

    printf("\n====================================================\n");
    printf("        RECEIVER SIDE\n");
    printf("====================================================\n");
    printf("Sender Codeword = %s\n", codeword);
    printf("\nEnter Received Codeword in Binary: ");
    scanf("%2047s", received);

    if (!isBinary(received)) {
        printf("Received Codeword Validation : INVALID\n");
        return 0;
    }

    if (strlen(received) != strlen(codeword)) {
        printf("Received Codeword Length : INVALID\n");
        printf("Expected Length = %d bits\n", (int)strlen(codeword));
        return 0;
    }

    printf("\nReceived Codeword     : %s\n", received);
    printf("Generator Used        : %s\n", generator);

    modulo2Divide(received, generator, receiverRemainder);
    printf("Receiver Remainder    : %s\n", receiverRemainder);

    printf("\n====================================================\n");
    printf("       ERROR DETECTION\n");
    printf("====================================================\n");

    if (isZeroRemainder(receiverRemainder)) {
        printf("Remainder Status : ALL ZEROS\n");
        printf("Error Detection  : NO ERROR DETECTED\n");
        printf("Decision        : ACCEPT CODEWORD\n");

        strncpy(receiverData, received, dataLength);
        receiverData[dataLength] = '\0';
        printf("Receiver Data Word : %s\n", receiverData);

        if (inputType == 2) {
            binaryToPoly(receiverData, receiverDataPoly);
            printf("Receiver Data Polynomial : %s\n", receiverDataPoly);
        }
        printf("\nSTATUS : DATA ACCEPTED SUCCESSFULLY\n");
    } else {
        printf("Remainder Status : NON-ZERO\n");
        printf("Error Detection  : ERROR DETECTED\n");
        printf("Decision        : DISCARD CODEWORD\n");
        printf("Receiver Data Word : NOT ACCEPTED\n");
        printf("\nSTATUS : CORRUPTED DATA DISCARDED\n");
    }

    printf("\n====================================================\n");
    return 0;
}
