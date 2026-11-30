#include <stdio.h>

struct Group {
    char name[50];
    int subnets;
    int required;
    int blockSize;
    int prefix;
};

int nextPowerOfTwo(int n)
{
    int p = 1;

    while (p < n) {
        p = p * 2;
    }

    return p;
}

int findPrefix(int blockSize)
{
    int bits = 0;

    while (blockSize > 1) {
        blockSize = blockSize / 2;
        bits++;
    }

    return 32 - bits;
}

unsigned long ipToNumber(int a, int b, int c, int d)
{
    return (unsigned long)a * 256 * 256 * 256 +
           (unsigned long)b * 256 * 256 +
           (unsigned long)c * 256 + d;
}

void printIP(unsigned long ip)
{
    int a, b, c, d;

    a = ip / (256UL * 256 * 256);
    ip = ip % (256UL * 256 * 256);
    b = ip / (256UL * 256);
    ip = ip % (256UL * 256);
    c = ip / 256;
    d = ip % 256;

    printf("%d.%d.%d.%d", a, b, c, d);
}

void printMask(int prefix)
{
    int mask[4] = {0, 0, 0, 0};
    int fullBytes = prefix / 8;
    int remainingBits = prefix % 8;

    for (int i = 0; i < fullBytes; i++) {
        mask[i] = 255;
    }

    if (fullBytes < 4 && remainingBits > 0) {
        int value = 0;
        int bit = 128;

        for (int i = 0; i < remainingBits; i++) {
            value = value + bit;
            bit = bit / 2;
        }

        mask[fullBytes] = value;
    }

    printf("%d.%d.%d.%d", mask[0], mask[1], mask[2], mask[3]);
}

int main(void)
{
    int a, b, c, d;
    int basePrefix;
    int n;
    struct Group groups[20];

    printf("Enter base network IP: ");
    scanf("%d.%d.%d.%d", &a, &b, &c, &d);
    printf("Enter prefix length: ");
    scanf("%d", &basePrefix);
    printf("Enter number of groups: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("\nGroup %d\n", i + 1);
        printf("Enter group name: ");
        scanf(" %49[^\n]", groups[i].name);
        printf("Enter number of subnets: ");
        scanf("%d", &groups[i].subnets);
        printf("Enter addresses required per subnet: ");
        scanf("%d", &groups[i].required);

        groups[i].blockSize = nextPowerOfTwo(groups[i].required);
        groups[i].prefix = findPrefix(groups[i].blockSize);
    }

    unsigned long baseIP = ipToNumber(a, b, c, d);
    unsigned long currentIP = baseIP;
    unsigned long totalAddresses = 1;
    unsigned long totalAllocated = 0;
    unsigned long alignmentUnused = 0;

    for (int i = 0; i < 32 - basePrefix; i++) {
        totalAddresses = totalAddresses * 2;
    }

    unsigned long lastNetworkIP = baseIP + totalAddresses - 1;

    printf("\n\n========== SUBNET ALLOCATION ==========\n");

    for (int i = 0; i < n; i++) {
        unsigned long remainder = currentIP % groups[i].blockSize;

        if (remainder != 0) {
            unsigned long unused = groups[i].blockSize - remainder;

            printf("\nAlignment unused range: ");
            printIP(currentIP);
            printf(" - ");
            printIP(currentIP + unused - 1);
            printf("\n");

            alignmentUnused += unused;
            currentIP += unused;
        }

        unsigned long firstNetwork = currentIP;
        unsigned long firstBroadcast =
            firstNetwork + groups[i].blockSize - 1;
        unsigned long lastNetwork =
            firstNetwork +
            (unsigned long)(groups[i].subnets - 1) * groups[i].blockSize;
        unsigned long lastBroadcast =
            lastNetwork + groups[i].blockSize - 1;

        if (lastBroadcast > lastNetworkIP) {
            printf("\nERROR: Not enough IP addresses available!\n");
            return 0;
        }

        printf("\n----------------------------------------\n");
        printf("Group: %s\n", groups[i].name);
        printf("Number of Subnets: %d\n", groups[i].subnets);
        printf("Addresses per Subnet: %d\n", groups[i].required);
        printf("Prefix: /%d\n", groups[i].prefix);
        printf("Subnet Mask: ");
        printMask(groups[i].prefix);
        printf("\n");

        printf("\nFirst Subnet:\n");
        printf("Network Address : ");
        printIP(firstNetwork);
        printf("/%d\n", groups[i].prefix);
        printf("First Host     : ");
        printIP(firstNetwork + 1);
        printf("\n");
        printf("Last Host      : ");
        printIP(firstBroadcast - 1);
        printf("\n");
        printf("Broadcast      : ");
        printIP(firstBroadcast);
        printf("\n");

        printf("\nLast Subnet:\n");
        printf("Network Address : ");
        printIP(lastNetwork);
        printf("/%d\n", groups[i].prefix);
        printf("First Host     : ");
        printIP(lastNetwork + 1);
        printf("\n");
        printf("Last Host      : ");
        printIP(lastBroadcast - 1);
        printf("\n");
        printf("Broadcast      : ");
        printIP(lastBroadcast);
        printf("\n");

        totalAllocated +=
            (unsigned long)groups[i].subnets * groups[i].blockSize;
        currentIP = lastBroadcast + 1;
    }

    printf("\n\n========== SUMMARY ==========\n");
    printf("Total addresses in network : %lu\n", totalAddresses);
    printf("Total allocated addresses  : %lu\n", totalAllocated);
    printf("Unused due to alignment   : %lu\n", alignmentUnused);
    printf("Remaining addresses       : %lu\n",
           totalAddresses - totalAllocated);

    return 0;
}
