#include <stdio.h>


static int symuluj(int n, int k, int out[]) {
    int krag[31];
    int ile = n;
    int poz = 0;
    int i, odp = 0;

    for (i = 0; i < n; i++)
        krag[i] = i + 1;

    while (ile > 1) {
        int idx = (poz + k - 1) % ile;
        out[odp++] = krag[idx];

        for (i = idx; i < ile - 1; i++)
            krag[i] = krag[i + 1];
        ile--;

        poz = idx % ile;
    }
    return krag[0];
}

int main() {
    int n, cel;
    int out[31];

    if (scanf("%d %d", &n, &cel) != 2)
        return 0;
    if (n < 2 || n > 30 || cel < 1 || cel > n)
        return 0;

    for (int k = 1; k <= n; k++) {
        int zwyciezca = symuluj(n, k, out);
        if (zwyciezca == cel) {
            printf("Krok: %d\n", k);
            printf("Odpadaja:");
            for (int i = 0; i < n - 1; i++)
                printf(" %d", out[i]);
            printf("\n");
            printf("Pozostaje: %d\n", zwyciezca);
            return 0;
        }
    }

    printf("brak\n");
    return 0;
}
