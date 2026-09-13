#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "./sorting/bubbleSort.c"
#include "./sorting/insertionSort.c"
#include "./sorting/mergeSort.c"
#include "./sorting/selectionSort.c"
#include "./sorting/quickSort.c"

typedef void (*SortFunction)(int, int *);

double benchmarkSort( const char *name, SortFunction sortFunction, const int *original,int count){
    int *copy = malloc(count * sizeof(int));

    if (copy == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return -1.0;
    }

    memcpy(copy, original, count * sizeof(int));

    struct timespec start;
    struct timespec end;

    clock_gettime(CLOCK_MONOTONIC, &start);

    sortFunction(count, copy);

    clock_gettime(CLOCK_MONOTONIC, &end);

    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1000000000.0;

    printf("%-15s: %.9f seconds\n", name, elapsed);

    free(copy);
    return elapsed;
}

int main(void)
{
    FILE *file = fopen("./datasets/random_50.txt", "r");
    FILE *csv = fopen("sorting_results.csv", "w");

    if (file == NULL) {
        perror("Cannot open dataset");
        return 1;
    }

    int capacity = 10;
    int count = 0;
    int *set = malloc(capacity * sizeof(int));

    if (set == NULL) {
        fclose(file);
        return 1;
    }

    while (fscanf(file, "%d", &set[count]) == 1) {
        count++;

        if (count == capacity) {
            capacity *= 2;

            int *newSet = realloc(set, capacity * sizeof(int));

            if (newSet == NULL) {
                free(set);
                fclose(file);
                return 1;
            }

            set = newSet;
        }
    }

    fclose(file);

    printf("Dataset size: %d\n\n", count);

    for(int i = 0;i<10;i++){
        printf("round %d :",i);
        benchmarkSort("Bubble Sort", bubbleSort, set, count);
    }

    for(int i = 0;i<10;i++){
        printf("round %d :",i);
        benchmarkSort("Insertion Sort", insertionSort, set, count);
    }

    for(int i = 0;i<10;i++){
        printf("round %d :",i);
        benchmarkSort("Merge Sort", mergeSort, set, count);
    }

    for(int i = 0;i<10;i++){
        printf("round %d :",i);
        benchmarkSort("Quick Sort", quickSort, set, count);
    }

    for(int i = 0;i<10;i++){
        printf("round %d :",i);
        benchmarkSort("Selection Sort", selectionSort, set, count);
    }

    free(set);
    return 0;
}