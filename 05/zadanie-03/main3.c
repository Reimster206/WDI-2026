#include <stdlib.h>
#include <stdio.h>

int main()
{
    int liczba, kopia;
    int suma = 0;
    int iloczyn = 1;

    printf("Podaj liczbe: ");
    scanf("%d", &liczba);

    kopia = liczba;

    while (kopia > 0) {
        int cyfra = kopia % 10;

        suma += cyfra;
        iloczyn *= cyfra;

        kopia /= 10;
    }

    if (suma == liczba) {
        printf("Warunek I jest spelniony.\n");
    }
    else {
        printf("Warunek I nie jest spelniony.\n");
    }

    if (iloczyn == liczba) {
        printf("Warunek II jest spelniony.\n");
    }
    else {
        printf("Warunek II nie jest spelniony.\n");
    }

    return 0;
}
