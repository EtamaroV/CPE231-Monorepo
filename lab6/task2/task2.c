#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int time;
    int value;
} brand;

int main()
{
    int brands_count, max_time;
    scanf("%d %d", &brands_count, &max_time);

    brand *brands = (brand *)malloc(brands_count * sizeof(brand));

    for (int i = 0; i < brands_count; i++)
    {
        scanf("%d %d", &brands[i].time, &brands[i].value);
    }

    int **knapsack = (int **)malloc(brands_count + 1 * sizeof(int));
    for (int i = 0; i < brands_count + 1; i++)
    {
        knapsack[i] = (int *)calloc(max_time + 1, sizeof(int *));
    }

    for (int n = 1; n < brands_count + 1; n++)
    {
        for (int w = 1; w < max_time + 1; w++)
        {
            if (w < brands[n - 1].time)
            {
                knapsack[n][w] = knapsack[n - 1][w];
            }
            else
            {
                int select_v = knapsack[n - 1][w - brands[n - 1].time] + brands[n - 1].value;
                if (select_v > knapsack[n - 1][w])
                {
                    knapsack[n][w] = select_v;
                }
                else
                {
                    knapsack[n][w] = knapsack[n - 1][w];
                }
            }
        }
    }

    printf("%d", knapsack[brands_count][max_time]);

    return 0;
}