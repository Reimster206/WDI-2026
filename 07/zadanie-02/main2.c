
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void dzielenie_liczby(int k, char b[4])
{
    int i;

    for (i = 3; i >= 0; i--) {
        b[i] = (char)(k % 10 + '0');
        k = k / 10;
    }
}

int main()
{
    srand((unsigned int)time(NULL));

    int r = rand() % 10000;

    char b[4] = {'0', '0', '0', '0'};
    char a[5];

    int licznik = 0;
    int x, y;
    int uzyte[4];

    dzielenie_liczby(r, b);

    printf("-- ZGADNIJ KOD SEJFU --\n");

    for (;;) {

        printf("Podaj kod (4 cyfry): ");
        scanf("%4s", a);

        licznik++;

        x = 0;
        y = 0;

        for (int i = 0; i < 4; i++) {
            uzyte[i] = 0;
        }

        for (int i = 0; i < 4; i++) {
            if (a[i] == b[i]) {
                x++;
                uzyte[i] = 1;
            }
        }

        for (int i = 0; i < 4; i++) {

            if (a[i] == b[i]) {
                continue;
            }

            for (int j = 0; j < 4; j++) {

                if (uzyte[j] == 0 && a[i] == b[j]) {
                    y++;
                    uzyte[j] = 1;
                    break;
                }
            }
        }

        printf("%d | %d\n", x, y);

        if (x == 4) {
            printf("Sejf otwarty!\n");
            printf("Liczba prob: %d\n", licznik);
            break;
        }
    }

    return 0;
}
