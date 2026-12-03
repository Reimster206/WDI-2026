#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

int main()
{
    char slowo[21];
    int licznik=0;
    printf("podaj slowo: ");
    scanf("%20s",slowo);
    for(int i=0;slowo[i]!='\0';i++){
        char znak =tolower(slowo[i]);
        if(znak=='a'|| znak=='e'|| znak=='i'|| znak=='o'|| znak=='u'|| znak=='y'){
            licznik++;
        }
    }
    printf("liczba samoglosek: %d",licznik);
    return 0;
}
