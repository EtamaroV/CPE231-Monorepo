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

/* ฟังก์ชันโหลด Dataset */
int loadDataset(const char *filename, int **set, int *count)
{
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        perror("Cannot open dataset");
        return 0;
    }

    int capacity = 10;
    *count = 0;
    *set = malloc(capacity * sizeof(int));

    if (*set == NULL) {
        fclose(file);
        return 0;
    }

    while (fscanf(file, "%d", &(*set)[*count]) == 1) {
        (*count)++;

        if (*count == capacity) {
            capacity *= 2;

            int *newSet = realloc(*set, capacity * sizeof(int));

            if (newSet == NULL) {
                free(*set);
                fclose(file);
                return 0;
            }

            *set = newSet;
        }
    }

    fclose(file);
    return 1;
}

double benchmarkSort(
    const char *name,
    SortFunction sortFunction,
    const int *original,
    int count
) {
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

    double elapsed =
        (end.tv_sec - start.tv_sec) +
        (end.tv_nsec - start.tv_nsec) / 1000000000.0;

    printf("%-15s: %.9f seconds\n", name, elapsed);

    free(copy);
    return elapsed;
}

int main(void)
{
    int datasetNumber;

    printf("Enter dataset number: ");
    scanf("%d", &datasetNumber);

    char randomFilename[100];
    char sortedFilename[100];
    char reverseFilename[100];

    snprintf(
        randomFilename,
        sizeof(randomFilename),
        "./datasets/random_%d.txt",
        datasetNumber
    );

    snprintf(
        sortedFilename,
        sizeof(sortedFilename),
        "./datasets/sorted_%d.txt",
        datasetNumber
    );

    snprintf(
        reverseFilename,
        sizeof(reverseFilename),
        "./datasets/reverse_%d.txt",
        datasetNumber
    );

    int *randomSet = NULL;
    int *sortedSet = NULL;
    int *reverseSet = NULL;

    int randomCount = 0;
    int sortedCount = 0;
    int reverseCount = 0;

    if (!loadDataset(randomFilename, &randomSet, &randomCount)) {
        return 1;
    }

    if (!loadDataset(sortedFilename, &sortedSet, &sortedCount)) {
        free(randomSet);
        return 1;
    }

    if (!loadDataset(reverseFilename, &reverseSet, &reverseCount)) {
        free(randomSet);
        free(sortedSet);
        return 1;
    }

    char filename[100];

    snprintf(
        filename,
        sizeof(filename),
        "sorting_%d_results.csv",
        datasetNumber
    );

    FILE *csv = fopen(filename, "w");

    if (csv == NULL) {
        perror("Cannot create CSV file");
        free(randomSet);
        free(sortedSet);
        free(reverseSet);
        return 1;
    }

    fprintf(
        csv,
        "algorithm,round,dataset_size,"
        "elapsed_seconds_random,"
        "elapsed_seconds_sorted,"
        "elapsed_seconds_reverse\n"
    );

    printf("Random dataset size: %d\n", randomCount);
    printf("Sorted dataset size: %d\n", sortedCount);
    printf("Reverse dataset size: %d\n\n", reverseCount);

    for (int i = 0; i < 10; i++) {
        printf("round %d:\n", i + 1);

        double randomTime = benchmarkSort(
            "Bubble Sort",
            bubbleSort,
            randomSet,
            randomCount
        );

        double sortedTime = benchmarkSort(
            "Bubble Sort",
            bubbleSort,
            sortedSet,
            sortedCount
        );

        double reverseTime = benchmarkSort(
            "Bubble Sort",
            bubbleSort,
            reverseSet,
            reverseCount
        );

        fprintf(
            csv,
            "Bubble Sort,%d,%d,%.9f,%.9f,%.9f\n",
            i + 1,
            randomCount,
            randomTime,
            sortedTime,
            reverseTime
        );
    }

    for (int i = 0; i < 10; i++) {
        printf("round %d:\n", i + 1);

        double randomTime = benchmarkSort(
            "Insertion Sort",
            insertionSort,
            randomSet,
            randomCount
        );

        double sortedTime = benchmarkSort(
            "Insertion Sort",
            insertionSort,
            sortedSet,
            sortedCount
        );

        double reverseTime = benchmarkSort(
            "Insertion Sort",
            insertionSort,
            reverseSet,
            reverseCount
        );

        fprintf(
            csv,
            "Insertion Sort,%d,%d,%.9f,%.9f,%.9f\n",
            i + 1,
            randomCount,
            randomTime,
            sortedTime,
            reverseTime
        );
    }

    for (int i = 0; i < 10; i++) {
        printf("round %d:\n", i + 1);

        double randomTime = benchmarkSort(
            "Merge Sort",
            mergeSort,
            randomSet,
            randomCount
        );

        double sortedTime = benchmarkSort(
            "Merge Sort",
            mergeSort,
            sortedSet,
            sortedCount
        );

        double reverseTime = benchmarkSort(
            "Merge Sort",
            mergeSort,
            reverseSet,
            reverseCount
        );

        fprintf(
            csv,
            "Merge Sort,%d,%d,%.9f,%.9f,%.9f\n",
            i + 1,
            randomCount,
            randomTime,
            sortedTime,
            reverseTime
        );
    }

    for (int i = 0; i < 10; i++) {
        printf("round %d:\n", i + 1);

        double randomTime = benchmarkSort(
            "Quick Sort",
            quickSort,
            randomSet,
            randomCount
        );

        double sortedTime = benchmarkSort(
            "Quick Sort",
            quickSort,
            sortedSet,
            sortedCount
        );

        double reverseTime = benchmarkSort(
            "Quick Sort",
            quickSort,
            reverseSet,
            reverseCount
        );

        fprintf(
            csv,
            "Quick Sort,%d,%d,%.9f,%.9f,%.9f\n",
            i + 1,
            randomCount,
            randomTime,
            sortedTime,
            reverseTime
        );
    }

    for (int i = 0; i < 10; i++) {
        printf("round %d:\n", i + 1);

        double randomTime = benchmarkSort(
            "Selection Sort",
            selectionSort,
            randomSet,
            randomCount
        );

        double sortedTime = benchmarkSort(
            "Selection Sort",
            selectionSort,
            sortedSet,
            sortedCount
        );

        double reverseTime = benchmarkSort(
            "Selection Sort",
            selectionSort,
            reverseSet,
            reverseCount
        );

        fprintf(
            csv,
            "Selection Sort,%d,%d,%.9f,%.9f,%.9f\n",
            i + 1,
            randomCount,
            randomTime,
            sortedTime,
            reverseTime
        );
    }

    free(randomSet);
    free(sortedSet);
    free(reverseSet);

    fclose(csv);

    return 0;
}