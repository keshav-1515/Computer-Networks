#include <stdio.h>
#include <string.h>

int isPowerOfTwo(int x)
{
    return x && !(x & (x - 1));
}

int main(void)
{
    char data[64];
    int codeword[64];
    int received[64];
    int m;
    int r = 0;
    int n;
    int dataIndex = 0;
    int errorPos = 0;

    printf("Enter data bits: ");
    scanf("%s", data);

    m = strlen(data);

    while ((1 << r) < (m + r + 1)) {
        r++;
    }

    n = m + r;

    printf("\n--- SENDER SIDE ---\n");
    printf("Number of Data Bits = %d\n", m);
    printf("Number of Parity Bits = %d\n", r);
    printf("Total Codeword Length = %d\n", n);

    for (int i = 1; i <= n; i++) {
        if (isPowerOfTwo(i)) {
            codeword[i] = 0;
        } else {
            codeword[i] = data[dataIndex++] - '0';
        }
    }

    printf("\nParity Bits:\n");
    for (int i = 0; i < r; i++) {
        int parityPosition = 1 << i;
        int parity = 0;

        for (int j = 1; j <= n; j++) {
            if ((j & parityPosition) && j != parityPosition) {
                parity ^= codeword[j];
            }
        }

        codeword[parityPosition] = parity;
        printf("P%d = %d\n", parityPosition, codeword[parityPosition]);
    }

    printf("\nGenerated Codeword: ");
    for (int i = 1; i <= n; i++) {
        printf("%d", codeword[i]);
    }
    printf("\n");

    printf("\n--- RECEIVER SIDE ---\n");
    printf("Enter received codeword (%d bits): ", n);

    char receivedString[64];
    scanf("%s", receivedString);

    if ((int)strlen(receivedString) != n) {
        printf("Invalid codeword length.\n");
        return 0;
    }

    for (int i = 1; i <= n; i++) {
        received[i] = receivedString[i - 1] - '0';
    }

    int syndrome[10];
    for (int i = 0; i < r; i++) {
        int parityPosition = 1 << i;
        int parity = 0;

        for (int j = 1; j <= n; j++) {
            if (j & parityPosition) {
                parity ^= received[j];
            }
        }

        syndrome[i] = parity;
        if (parity != 0) {
            errorPos += parityPosition;
        }
    }

    printf("\nSyndrome = ");
    for (int i = r - 1; i >= 0; i--) {
        printf("%d", syndrome[i]);
    }
    printf("\n");

    if (errorPos == 0) {
        printf("No error detected.\n");
    } else if (errorPos <= n) {
        printf("Error detected at bit position %d.\n", errorPos);
        received[errorPos] ^= 1;
        printf("Error corrected successfully.\n");
    } else {
        printf("Invalid syndrome / multiple-bit error may have occurred.\n");
        return 0;
    }

    printf("\nCorrected Codeword: ");
    for (int i = 1; i <= n; i++) {
        printf("%d", received[i]);
    }
    printf("\n");

    printf("Recovered Data Word: ");
    for (int i = 1; i <= n; i++) {
        if (!isPowerOfTwo(i)) {
            printf("%d", received[i]);
        }
    }
    printf("\n");

    return 0;
}
