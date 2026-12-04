#include <stdlib.h>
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

void wczytajMacierz(int macierz[MAX][MAX], int wiersze, int kolumny) {
    int i, j;

    for (i = 0; i < wiersze; i++) {
        for (j = 0; j < kolumny; j++) {
            printf("Podaj element [%d][%d]: ", i + 1, j + 1);
            scanf("%d", &macierz[i][j]);
        }
    }
}

void wyswietlMacierz(int macierz[MAX][MAX], int wiersze, int kolumny) {
    int i, j;

    printf("\nMacierz:\n");

    for (i = 0; i < wiersze; i++) {
        for (j = 0; j < kolumny; j++) {
            printf("%4d", macierz[i][j]);
        }
        printf("\n");
    }
}

int mnozMacierze(int A[MAX][MAX], int B[MAX][MAX],int C[MAX][MAX],int wA, int kA, int wB, int kB) {

    if (kA != wB) {
        return -1;
    }

    for (int i = 0; i < wA; i++) {
        for (int j = 0; j < kB; j++) {

            C[i][j] = 0;

            for (int k = 0; k < kA; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    return 0;
}

int main() {

    int A[MAX][MAX];
    int B[MAX][MAX];
    int C[MAX][MAX];

    int wA, kA;
    int wB, kB;

    printf("PIERWSZA MACIERZ\n");
    wczytajRozmiar(&wA, &kA);
    wczytajMacierz(A, wA, kA);

    printf("\nDRUGA MACIERZ\n");
    wczytajRozmiar(&wB, &kB);
    wczytajMacierz(B, wB, kB);

    printf("\nPIERWSZA MACIERZ:");
    wyswietlMacierz(A, wA, kA);

    printf("\nDRUGA MACIERZ:");
    wyswietlMacierz(B, wB, kB);

    if (mnozMacierze(A, B, C, wA, kA, wB, kB) == -1) {
        printf("\nNie mozna pomnozyc tych macierzy!\n");
    }
    else {
        printf("\nWYNIK MNOZENIA:");
        wyswietlMacierz(C, wA, kB);
    }

    return 0;
}
