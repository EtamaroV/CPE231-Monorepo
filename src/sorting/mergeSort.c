#include <stdio.h>
#include <stdlib.h>

void merge(int* set, int l,int m, int r){
    int nl = m-l+1;
    int nr = r-m;
    int ml[nl], mr[nr];
    for(int i = 0; i < nl;i++) ml[i] = set[l+i];
    for(int i = 0; i < nr;i++) mr[i] = set[m+1+i];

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
        while(k <= r){
            // printf("insert : %d",mr[j]);
            set[k] = mr[j];
            j++;
            k++;
        }
    } else {
        while(k <= r){
            // printf("insert : %d",ml[i]);
            set[k] = ml[i];
            i++;
            k++;
        }
    }
}

void recursive_mergeSort(int l,int r, int* set){
    // printf("recieved : %d", set[l]);
    if (l < r){
        int m = l + (r-l)/2;
        recursive_mergeSort(l,m,set);
        recursive_mergeSort(m+1,r,set);

        merge(set,l,m,r);
    }
}



void mergeSort(int count,int* set){
    int l = 0;
    int r = count - 1;
    recursive_mergeSort(l, r, set);
    // for(int i = 0;i<count;i++){
    //     printf("%d\n",set[i]);
    // }
}