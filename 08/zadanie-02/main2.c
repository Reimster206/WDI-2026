#include <stdio.h>
#include <stdlib.h>

#define MAKS 6

int main(void)
{
    int macierz[MAKS][MAKS];
    int minWiersz[MAKS], maxKolumn[MAKS];
    int w, k;

    if (scanf("%d %d", &w, &k) != 2) return 0;

    for (int i = 0; i < w; i++)
        for (int j = 0; j < k; j++)
            scanf("%d", &macierz[i][j]);

    for (int i = 0; i < w; i++) {
        minWiersz[i] = macierz[i][0];
        for (int j = 1; j < k; j++)
            if (macierz[i][j] < minWiersz[i])
                minWiersz[i] = macierz[i][j];
    }

    for (int j = 0; j < k; j++) {
        maxKolumn[j] = macierz[0][j];
        for (int i = 1; i < w; i++)
            if (macierz[i][j] > maxKolumn[j])
                maxKolumn[j] = macierz[i][j];
    }

    int maximin = minWiersz[0];
    for (int i = 1; i < w; i++)
        if (minWiersz[i] > maximin)
            maximin = minWiersz[i];

    int minimax = maxKolumn[0];
    for (int j = 1; j < k; j++)
        if (maxKolumn[j] < minimax)
            minimax = maxKolumn[j];

    printf("Minima wierszy:");
    for (int i = 0; i < w; i++)
        printf(" %d", minWiersz[i]);
    printf("\n");

    printf("Maksima kolumn:");
    for (int j = 0; j < k; j++)
        printf(" %d", maxKolumn[j]);
    printf("\n");

    printf("Maximin: %d\n", maximin);
    printf("Minimax: %d\n", minimax);

    printf("Punkty siodlowe:\n");
    int znaleziono = 0;
    if (maximin == minimax) {
        for (int i = 0; i < w; i++)
            for (int j = 0; j < k; j++)
                if (macierz[i][j] == minWiersz[i] &&
                    macierz[i][j] == maxKolumn[j]) {
                    printf("%d %d %d\n", i + 1, j + 1, macierz[i][j]);
                    znaleziono = 1;
                }
    }
    if (!znaleziono)
        printf("brak\n");

    return 0;
}
