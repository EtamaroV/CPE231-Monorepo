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

double benchmarkSort( const char *name, SortFunction sortFunction, const int *original,int count,FILE *csv,int round){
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

    /* บันทึกหนึ่งแถวลง CSV */
    fprintf(csv, "%s,%d,%d,%.9f\n",name, round, count, elapsed);

    free(copy);
    return elapsed;
}

int main(void)
{   
    int datasetNumber;

    printf("Enter dataset number: ");
    scanf("%d",&datasetNumber);

    char datasetFilename[100];
    snprintf(datasetFilename, sizeof(datasetFilename), "./datasets/random_%d.txt", datasetNumber);

    FILE *file = fopen(datasetFilename, "r");
    
    // FILE *file = fopen("./datasets/random_50.txt", "r");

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

    char filename[100];
    snprintf(filename,sizeof(filename),"../data/input/sorting_%d_results.csv", datasetNumber);

    FILE *csv = fopen(filename, "w");

    if (csv == NULL) {
        perror("Cannot create CSV file");
        free(set);
        return 1;
    }
    fprintf(csv, "algorithm,round,dataset_size,elapsed_seconds\n");

    
    printf("Dataset size: %d\n\n", count);

    for(int i = 0;i<10;i++){
        printf("round %d :",i);
        benchmarkSort("Bubble Sort", bubbleSort, set, count, csv,i+1);
    }

    for(int i = 0;i<10;i++){
        printf("round %d :",i);
        benchmarkSort("Insertion Sort", insertionSort, set, count, csv,i+1);
    }

    for(int i = 0;i<10;i++){
        printf("round %d :",i);
        benchmarkSort("Merge Sort", mergeSort, set, count, csv,i+1);
    }

    for(int i = 0;i<10;i++){
        printf("round %d :",i);
        benchmarkSort("Quick Sort", quickSort, set, count, csv,i+1);
    }

    for(int i = 0;i<10;i++){
        printf("round %d :",i);
        benchmarkSort("Selection Sort", selectionSort, set, count, csv,i+1);
    }

    free(set);
    fclose(csv);
    return 0;

}