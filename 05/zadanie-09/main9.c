#include <stdio.h>

#define MAX 6

void wczytajRozmiar(int *wiersze, int *kolumny) {
    do {
        printf("Podaj liczbe wierszy (1-6): ");
        scanf("%d", wiersze);

        printf("Podaj liczbe kolumn (1-6): ");
        scanf("%d", kolumny);

        if (*wiersze < 1 || *wiersze > MAX ||
            *kolumny < 1 || *kolumny > MAX) {
            printf("Nieprawidlowy rozmiar! Sprobuj ponownie.\n");
        }

    } while (*wiersze < 1 || *wiersze > MAX ||
             *kolumny < 1 || *kolumny > MAX);
}

void wczytajMacierz(int macierz[MAX][MAX],
                    int wiersze, int kolumny) {
    int i, j;

    for (i = 0; i < wiersze; i++) {
        for (j = 0; j < kolumny; j++) {
            printf("Podaj element [%d][%d]: ", i + 1, j + 1);
            scanf("%d", &macierz[i][j]);
        }
    }
}

void wyswietlMacierz(int macierz[MAX][MAX],
                     int wiersze, int kolumny) {
    int i, j;

    printf("\nMacierz:\n");

    for (i = 0; i < wiersze; i++) {
        for (j = 0; j < kolumny; j++) {
            printf("%4d", macierz[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int macierz[MAX][MAX];
    int wiersze, kolumny;

    wczytajRozmiar(&wiersze, &kolumny);

    wczytajMacierz(macierz, wiersze, kolumny);

    wyswietlMacierz(macierz, wiersze, kolumny);

    return 0;
}
