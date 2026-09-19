#include <stdio.h>
#include <string.h>
#include "PortfolioStruct.h"
#include "heapSort.c"

int main(){
    int count;
    double buffer;
    char portid[10];

    scanf("%d",&count);
    Portfolio portfolios[count];
    for (int i = 0; i < count;i++){
        scanf("%9s : %lf", portid, &buffer);
        strcpy(portfolios[i].portfolioid,portid);
        portfolios[i].riskscore = buffer;
    }
    int len = sizeof(portfolios)/sizeof(Portfolio);
    printf("Unsorted\n");
    for(int i = 0; i < len; i++){
        printf("%s : %lf\n", portfolios[i].portfolioid,portfolios[i].riskscore);
    }
    heapSort(portfolios,count);
    printf("Sorted\n");
    for(int i = 0; i < len; i++){
        printf("%s : %lf\n", portfolios[i].portfolioid,portfolios[i].riskscore);
    }
}