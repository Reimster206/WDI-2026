#include <stdio.h>

int main()
{
    int odw[4] = {1, 3, 9, 27};
    int masa;

    int najlepsze[4] = {0};
    int min = 5;

    printf("Podaj mase przedmiotu (1-40): ");
    scanf("%d", &masa);

    if (masa < 1 || masa > 40) {
        printf("Niepoprawna masa!\n");
        return 0;
    }

    for (int i = 0; i < 81; i++) {

        int liczba = i;
        int lewa = masa;
        int prawa = 0;
        int licznik = 0;
        int ustawienie[4];

        for (int j = 0; j < 4; j++) {

            ustawienie[j] = liczba % 3;
            liczba = liczba / 3;

            if (ustawienie[j] == 1) {
                lewa += odw[j];
                licznik++;
            }
            else if (ustawienie[j] == 2) {
                prawa += odw[j];
                licznik++;
            }
        }

        if (lewa == prawa && licznik < min) {

            min = licznik;

            for (int j = 0; j < 4; j++) {
                najlepsze[j] = ustawienie[j];
            }
        }
    }

    printf("Lewa: ");

    int znaleziono = 0;

    for (int i = 0; i < 4; i++) {
        if (najlepsze[i] == 1) {
            printf("%d ", odw[i]);
            znaleziono = 1;
        }
    }

    if (!znaleziono) {
        printf("brak");
    }

    printf("\nPrawa: ");

    znaleziono = 0;

    for (int i = 0; i < 4; i++) {
        if (najlepsze[i] == 2) {
            printf("%d ", odw[i]);
            znaleziono = 1;
        }
    }

    if (!znaleziono) {
        printf("brak");
    }

    printf("\nLiczba odwaznikow: %d\n", min);

    return 0;
}
