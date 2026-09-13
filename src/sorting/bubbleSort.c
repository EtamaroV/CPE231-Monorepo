#include <stdio.h>

void bubbleSort(int count, int* set){
    for(int i = 0; i < count-1;i++){
        for (int j = 0; j < count -1 - i; j++){
            if (set[j] > set[j+1]){
                //printf("switch : %d : %d\n",set[j], set[j+1]);
                int temp = set[j];
                set[j] = set[j+1];
                set[j+1] = temp;
            }
        }
        //printf("next number : %d\n", set[i+1]);
    }
}
