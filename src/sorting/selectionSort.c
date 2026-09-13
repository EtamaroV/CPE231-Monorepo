#include <stdio.h>

void selectionSort(int count, int *set)
{
    int minIndex;
    int temp;

    for (int i = 0; i < count - 1; i++) {
        minIndex = i;

        for (int j = i + 1; j < count; j++) {
            if (set[j] < set[minIndex]) {
                minIndex = j;
            }
        }

        temp = set[i];
        set[i] = set[minIndex];
        set[minIndex] = temp;
    }
}