#include <stdio.h>

void selectionSort(int count, int* set){
    int min,minIndex,temp;
    for(int i = 0; i < count - 1; i++){
        min = set[i];
        for (int j = i+1; j < count;j++){
            if (set[j] < min){
                min = set[j];
                minIndex = j;
            }
        }
        //printf("switch : %d : %d\n",set[i], set[minIndex]);
        temp = set[i];
        set[i] = set[minIndex];
        set[minIndex] = temp;
    }
}