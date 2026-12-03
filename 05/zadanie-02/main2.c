#include <stdio.h>
#include <stdlib.h>

int main()
{
    int liczba;
    int i = 0;

    scanf("%d", &liczba);

    char ciag[12], nowy[12];

    while (liczba > 0) {
        ciag[i] = (liczba % 10) + 48;
        liczba = liczba / 10;
        i++;
    }

    for (int j = 0; j < i; j++) {
        nowy[j] = ciag[i - 1 - j];
    }

    for (int j = 0; j < i; j++) {
    printf("%d ", nowy[j]);
}

    return 0;
}
