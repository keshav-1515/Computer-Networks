#include <stdio.h>

int main(void)
{
    int a, b, c, d;
    int m1, m2, m3, m4;
    int n1, n2, n3, n4;
    int h1, h2, h3, h4;
    int l1, l2, l3, l4;

    printf("Enter IP address: ");
    scanf("%d.%d.%d.%d", &a, &b, &c, &d);

    printf("Enter subnet mask: ");
    scanf("%d.%d.%d.%d", &m1, &m2, &m3, &m4);

    n1 = a & m1;
    n2 = b & m2;
    n3 = c & m3;
    n4 = d & m4;

    h1 = a & (255 - m1);
    h2 = b & (255 - m2);
    h3 = c & (255 - m3);
    h4 = d & (255 - m4);

    l1 = n1 | (255 - m1);
    l2 = n2 | (255 - m2);
    l3 = n3 | (255 - m3);
    l4 = n4 | (255 - m4);

    printf("\nNetwork ID  = %d.%d.%d.%d", n1, n2, n3, n4);
    printf("\nHost ID   = %d.%d.%d.%d", h1, h2, h3, h4);
    printf("\nFirst Address = %d.%d.%d.%d", n1, n2, n3, n4);
    printf("\nLast Address = %d.%d.%d.%d", l1, l2, l3, l4);

    return 0;
}
