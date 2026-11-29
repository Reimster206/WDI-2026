#include <stdio.h>
#include <stdlib.h>

#define ROZMIAR 3

int main() {
    int tablica[ROZMIAR][ROZMIAR][ROZMIAR][ROZMIAR][ROZMIAR];

    int i, j, k, l, m;
    int wybor, wartosc;

    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++)
            for (k = 0; k < 3; k++)
                for (l = 0; l < 3; l++)
                    for (m = 0; m < 3; m++)
                        tablica[i][j][k][l][m] = 0;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Wyswietl caly ZBIOR\n");
        printf("2. Wyswietl ZESTAW\n");
        printf("3. Wyswietl KOSTKE\n");
        printf("4. Wyswietl WARSTWE\n");
        printf("5. Wyswietl WIERSZ\n");
        printf("6. Edytuj wartosc\n");
        printf("0. Wyjscie\n");
        printf("Wybor: ");
        scanf("%d", &wybor);

        switch (wybor) {

        case 1:
            for (i = 0; i < 3; i++)
                for (j = 0; j < 3; j++)
                    for (k = 0; k < 3; k++)
                        for (l = 0; l < 3; l++) {
                            printf("\nZESTAW %d, KOSTKA %d, WARSTWA %d:\n",
                                   i + 1, j + 1, k + 1);

                            for (m = 0; m < 3; m++)
                                printf("%d ", tablica[i][j][k][l][m]);

                            printf("\n");
                        }
            break;

        case 2:
            printf("Podaj numer ZBIORU (1-3): ");
            scanf("%d", &i);

            if (i < 1 || i > 3) break;
            i--;

            for (j = 0; j < 3; j++)
                for (k = 0; k < 3; k++)
                    for (l = 0; l < 3; l++) {
                        printf("\nKOSTKA %d, WARSTWA %d:\n", j + 1, k + 1);

                        for (m = 0; m < 3; m++)
                            printf("%d ", tablica[i][j][k][l][m]);

                        printf("\n");
                    }
            break;

        case 3:
            printf("Podaj ZBIOR (1-3): ");
            scanf("%d", &i);
            printf("Podaj ZESTAW (1-3): ");
            scanf("%d", &j);

            if (i < 1 || i > 3 || j < 1 || j > 3) break;
            i--;
            j--;

            for (k = 0; k < 3; k++)
                for (l = 0; l < 3; l++) {
                    printf("\nWARSTWA %d:\n", k + 1);

                    for (m = 0; m < 3; m++)
                        printf("%d ", tablica[i][j][k][l][m]);

                    printf("\n");
                }
            break;

        case 4:
            printf("Podaj ZBIOR (1-3): ");
            scanf("%d", &i);
            printf("Podaj ZESTAW (1-3): ");
            scanf("%d", &j);
            printf("Podaj KOSTKE (1-3): ");
            scanf("%d", &k);

            if (i < 1 || i > 3 || j < 1 || j > 3 ||
                k < 1 || k > 3) break;

            i--;
            j--;
            k--;

            for (l = 0; l < 3; l++) {
                for (m = 0; m < 3; m++)
                    printf("%d ", tablica[i][j][k][l][m]);

                printf("\n");
            }
            break;

        case 5:
            printf("Podaj ZBIOR (1-3): ");
            scanf("%d", &i);
            printf("Podaj ZESTAW (1-3): ");
            scanf("%d", &j);
            printf("Podaj KOSTKE (1-3): ");
            scanf("%d", &k);
            printf("Podaj WARSTWE (1-3): ");
            scanf("%d", &l);

            if (i < 1 || i > 3 || j < 1 || j > 3 ||
                k < 1 || k > 3 || l < 1 || l > 3) break;

            i--;
            j--;
            k--;
            l--;

            for (m = 0; m < 3; m++)
                printf("%d ", tablica[i][j][k][l][m]);

            printf("\n");
            break;

        case 6:
            printf("Podaj ZBIOR (1-3): ");
            scanf("%d", &i);
            printf("Podaj ZESTAW (1-3): ");
            scanf("%d", &j);
            printf("Podaj KOSTKE (1-3): ");
            scanf("%d", &k);
            printf("Podaj WARSTWE (1-3): ");
            scanf("%d", &l);
            printf("Podaj WIERSZ (1-3): ");
            scanf("%d", &m);

            if (i < 1 || i > 3 || j < 1 || j > 3 ||
                k < 1 || k > 3 || l < 1 || l > 3 ||
                m < 1 || m > 3) {
                printf("Nieprawidlowe indeksy!\n");
                break;
            }

            printf("Podaj nowa wartosc: ");
            scanf("%d", &wartosc);

            tablica[i-1][j-1][k-1][l-1][m-1] = wartosc;

            printf("Wartosc zostala zmieniona!\n");
            break;

        case 0:
            printf("Koniec programu.\n");
            break;

        default:
            printf("Nieprawidlowy wybor!\n");
        }

    } while (wybor != 0);

    return 0;
}
