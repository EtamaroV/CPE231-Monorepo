#include <stdio.h>


void insertionSort(int count, int* set){
    for (int i = 0; i < count-1; i++){
        if (set[i+1] < set[i]){
            for (int j = i;j >= 0; j--){
                if (set[j+1] < set[j]){
                    //printf("switch : %d : %d\n",set[j], set[j+1]);
                    int temp = set[j+1];
                    set[j+1] = set[j];
                    set[j] = temp;
                    continue;
                }
                break;
            }
        }
    }
}