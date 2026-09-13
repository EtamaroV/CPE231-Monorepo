#include <stdio.h>
#include <stdlib.h>


void swap(int* set, int p1,int p2){
    if (p1 == p2) return;
    int temp = set[p1];
    set[p1] = set[p2];
    set[p2] = temp;
}

int partition(int* set, int l, int r){
    int pivot = l + (r-l)/2;
    swap(set,r,pivot);
    int i = l-1;
    for(int j = l;j < r;j++){
        if (set[j] < set[r]){
            i++;
            swap(set,j,i);
        }
   }
   i++;
   swap(set,i,r);
   return i;
}

// void quickSort( int l, int r,int* set){
//     if (l < r){
//     int pivot = partition(set,l,r);
//     quickSort(l,pivot-1,set);
//     quickSort(pivot+1,r,set);
//     }
// }

void recursive_quicksort(int l, int r,int* set){
    if (l < r){
    int pivot = partition(set,l,r);
    recursive_quicksort(l,pivot-1,set);
    recursive_quicksort(pivot+1,r,set);
    }
}

void quickSort( int count,int* set){
    int l = 0;
    int r = count -1;
    recursive_quicksort(l,r,set);
}