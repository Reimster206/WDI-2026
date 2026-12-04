#include <stdio.h>
#include <stdlib.h>

struct punkt{
    int x;
    int y;
};

int odlegosc(struct punkt p1,struct punkt p2){
    return abs(p1.x-p2.x)+abs(p1.y-p2.y);
}

int main()
{
    struct punkt p1;
    struct punkt p2;
     do {
        printf("Podaj x1 i y1 (-1000 do 1000): ");
        scanf("%d %d", &p1.x, &p1.y);
    } while (p1.x < -1000 || p1.x > 1000 || p1.y < -1000 || p1.y > 1000);
    do {
        printf("Podaj x2 i y2 (-1000 do 1000): ");
        scanf("%d %d", &p2.x, &p2.y);
    } while (p2.x < -1000 || p2.x > 1000 || p2.y < -1000 || p2.y > 1000);
    int odleglosc=0;
    odleglosc=odlegosc(p1,p2);
    printf("%d",odleglosc);


    return 0;
}
