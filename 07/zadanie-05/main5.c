#include <stdio.h>

int n, k, a[13], total;
int chosen[13];

int szukaj(int pos, int start, int sum) {
    if (pos == k) return 2 * sum == total;
    for (int i = start; i <= n - (k - pos) + 1; i++) {
        chosen[pos] = i;
        if (szukaj(pos + 1, i + 1, sum + a[i])) return 1;
    }
    return 0;
}

int main(void) {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; i++) {
        scanf("%d", &a[i]);
        total += a[i];
    }
    k = n / 2;

    if (total % 2 != 0) {
        printf("brak\n");
        return 0;
    }

    chosen[0] = 1;
    if (szukaj(1, 2, a[1])) {
        for (int i = 0; i < k; i++) {
            if (i) printf(" ");
            printf("%d", chosen[i]);
        }
        printf("\n");
    } else {
        printf("brak\n");
    }
    return 0;
}
