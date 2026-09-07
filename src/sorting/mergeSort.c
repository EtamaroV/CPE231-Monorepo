#include <stdio.h>
#include <stdlib.h>

void merge(int* set, int l,int m, int r){
    int nl = m-l;
    int nr = r-m+1;
    int ml[nl], mr[nr];
    for(int i = 0; i < nl;i++) ml[i] == set[nl+i];
    for (int i = 0; i < nl; i++){
        printf("%d " ,ml[i]);
    }
    
    for(int i = 0; i < nr;i++) mr[i] == set[m+1+i];
    for (int i = 0; i < nr; i++){
        printf("%d " ,mr[i]);
    }

    int i = 0,j = 0,k = l;
    while (i < nl && j < nr){
        if (ml[i] < mr[j]){
            // printf("insert : %d",ml[i]);
            set[k] = ml[i];
            i++;
        } else {
            // printf("insert : %d",mr[j]);
            set[k] = mr[j];
            j++;
        }
        k++;
    }
    if (i == nl){
        while(k < r){
            // printf("insert : %d",mr[j]);
            set[k] = mr[j];
            j++;
            k++;
        }
    } else {
        while(k < r){
            // printf("insert : %d",ml[i]);
            set[k] = ml[i];
            i++;
            k++;
        }
    }
}




void mergeSort(int l,int r, int* set){
    // printf("recieved : %d", set[l]);
    if (l < r){
        int m = l + (r-l)/2;
        mergeSort(l,m,set);
        mergeSort(m+1,r,set);

        merge(set,l,m,r);
    }
}