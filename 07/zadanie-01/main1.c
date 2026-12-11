#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    srand((unsigned int)time(NULL));
    int r = 1+rand()%100;
    int a;
    int licznik=0;
    printf("--Zgadnij liczbe--\n");
    printf("zgadnij wylosowana liczbe  przedzialu 1-100: ");
    for(;;){
        scanf("%d",&a);
        if(a>0&&a<101){
            licznik+=1;
            if(a==r){
                printf("trafiono; liczba prob: %d",licznik);
                return 0;
            }else if(a>r){
                printf("mniejsza\n");
                printf("podaj kolejna: ");
            }else{
                printf("wieksza\n");
                printf("podaj kolejna: ");
            }
        }else{
            printf("liczba poza zakresem\n");
            printf("podaj kolejna: ");
        }
    }
    return 0;
}
