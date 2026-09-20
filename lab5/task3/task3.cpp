#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <chrono>
using namespace std;

#define MAX_N 13
int dist_matrix[MAX_N][MAX_N];

void generate_dataset(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) {
                dist_matrix[i][j] = 0;
            } else {
                dist_matrix[i][j] = (rand() % 100) + 1;
            }
        }
    }
}


long long factorial(int n) {
    long long tmp = 1;
    for (int i = 2; i <= n; i++) tmp *= i;
    return tmp;
}

long long TSP_Exhaustive(int dist_matrix[][MAX_N], int N, int best_path[]) {

    long min_cost = 9223372036854775807;

    int n = N - 1;

    int *route = (int *)calloc(n, sizeof(int));
    int *direction = (int *)calloc(n, sizeof(int));

    for (int i = 0; i < n; i++) {
        route[i] = i + 1;
        direction[i] = -1;
    }

    while (true) {
        // คำนวณ Cost
        long long current_cost = dist_matrix[0][route[0]];

        for (int i = 0; i < n - 1; i++) {
            current_cost += dist_matrix[route[i]][route[i + 1]];
        }

        current_cost += dist_matrix[route[n - 1]][0];

        if (current_cost < min_cost) {
            min_cost = current_cost;
            
            // เก็บ best path
            best_path[0] = 0;
            for (int i = 0; i < n; i++) {
                best_path[i + 1] = route[i];
            }
            best_path[n + 1] = 0;
        }
        // ---------

        // johnson trotter หา permutaion ตัวถัดไป
        int largest_mobile = -1;
        int mobile_index = -1;
        
        // หา largest mobile
        for (int i = 0; i < n; i++) {
            if (direction[i] == -1 && i > 0) {
                if (route[i] > route[i-1] && route[i] > largest_mobile) {
                    largest_mobile = route[i];
                    mobile_index = i;
                }
            } else if (direction[i] == 1 && i < n - 1) {
                if (route[i] > route[i+1] && route[i] > largest_mobile) {
                    largest_mobile = route[i];
                    mobile_index = i;
                }
            }
        }
        if (mobile_index == -1) break; // หาไม่เจอ ครบแล้ว

        // swap
        int swap_index = mobile_index + direction[mobile_index];

        int tmp_value = route[mobile_index];
        route[mobile_index] = route[swap_index];
        route[swap_index] = tmp_value;

        int tmp_direction = direction[mobile_index];
        direction[mobile_index] = direction[swap_index];
        direction[swap_index] = tmp_direction;

        // reverse direction
        for (int i = 0; i < n; i++) {
            if (route[i] > largest_mobile) {
                direction[i] = -direction[i];
            }
        }

    }

    return min_cost;
}

string printPath(int path[], int n) {
    string tmp = "";
    for (int i = 0; i < n-1; i++) {
        tmp += to_string(path[i]) + " > ";
    }
    return tmp + to_string(path[n-1]) ;
}

int main() {
    srand(6767);

    int test_sizes[] = {7, 8, 9, 10, 11, 12, 13};
    int test_counts = sizeof(test_sizes) / sizeof(test_sizes[0]);

    printf("%-10s | %-20s | %-20s | %-70s | %-8s\n", "Cities (N)", "Paths (N-1)!", "Duration (s)", "Best Path", "Min Cost");
    printf("--------------------------------------------------------------------------------------------------------------------------------------------\n");

    for (int count = 0; count < test_counts; count++) {
        int n = test_sizes[count];
        generate_dataset(n);

        int best_path[n+1];

        auto start = chrono::high_resolution_clock::now();

        long long min_cost = TSP_Exhaustive(dist_matrix, n, best_path);

        auto end = chrono::high_resolution_clock::now();
        chrono::duration<double> duration_s = end - start;
        
        printf("%-10d | %-20lld | %-20.6f | %-70s | %-8lld\n", n, factorial(n-1), duration_s.count(), printPath(best_path, n+1).c_str(), min_cost);
        
    }

    return 0;
}