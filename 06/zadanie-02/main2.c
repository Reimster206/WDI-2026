#include <stdio.h>
#include <stdlib.h>

int main()
{
    int tab[3][3];
    int transpozycja[3][3];
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            printf("podaj element [%d][%d]: ",i+1,j+1);
            scanf("%d",&tab[i][j]);
        }
    }
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            transpozycja[j][i]=tab[i][j];
        }
    }
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            printf("%d ",transpozycja[i][j]);
        }
        printf("\n");
    }

    return 0;
}
