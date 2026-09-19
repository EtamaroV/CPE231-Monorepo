#include <stdio.h>
#include "PortfolioStruct.h"
//children = n+1, n+2 when n is parent



void heapify(Portfolio portfolios[], int n, int i){
    int largest = i;

    int l = 2*i + 1;
    int r = 2*i + 2;
    if (l < n && portfolios[l].riskscore > portfolios[largest].riskscore){
        largest = l;
    }
    if (r < n && portfolios[r].riskscore > portfolios[largest].riskscore){
        largest = r;
    }
    if (largest != i){
        Portfolio temp = portfolios[i];
        portfolios[i] = portfolios[largest];
        portfolios[largest] = temp;
        heapify(portfolios,n, largest);
    }
}

void heapSort(Portfolio portfolios[], int n){
    for(int i = n/2 -1; i >= 0; i--){
        heapify(portfolios,n,i);
    }
    for(int i = n-1; i > 0; i--){
        Portfolio temp = portfolios[i];
        portfolios[i] = portfolios[0];
        portfolios[0] = temp;
        heapify(portfolios,i, 0);
    }
}