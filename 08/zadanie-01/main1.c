#include <stdio.h>
#include <stdlib.h>

#define MAKS 6

int main()
{
    int incydencja[MAKS][MAKS];
    int stopien[MAKS];
    int n,m,u,v;

    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < n; i++){
        for (int j = 0; j < m; j++){
            incydencja[i][j] = 0;
        }
    }

    for (int j = 0; j < m; j++) {
        int u, v;
        scanf("%d %d", &u, &v);
        incydencja[u - 1][j] = 1;
        incydencja[v - 1][j] = 1;
    }
    printf("Macierz incydencji:\n");
    if (m == 0) {
        printf("brak krawedzi\n");
    } else {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (j) printf(" ");
                printf("%d", incydencja[i][j]);
            }
            printf("\n");
        }
    }

    for (int i = 0; i < n; i++) {
        stopien[i] = 0;
        for (int j = 0; j < m; j++)
            stopien[i] += incydencja[i][j];
    }

    printf("Stopnie:");
    for (int i = 0; i < n; i++)
        printf(" %d", stopien[i]);
    printf("\n");

    int najw = 0;
    for (int i = 1; i < n; i++)
        if (stopien[i] > stopien[najw])
            najw = i;

    printf("Wybrany wierzcholek: %d\n", najw + 1);
    int sasiad[MAKS] = {0};
    for (int j = 0; j < m; j++) {
        if (incydencja[najw][j] == 1) {
            for (int i = 0; i < n; i++)
                if (i != najw && incydencja[i][j] == 1)
                    sasiad[i] = 1;
        }
    }

    printf("Sasiedzi:");
    int jest = 0;
    for (int i = 0; i < n; i++) {
        if (sasiad[i]) {
            printf(" %d", i + 1);
            jest = 1;
        }
    }
    if (!jest) printf(" brak");
    printf("\n");




    return 0;
}
