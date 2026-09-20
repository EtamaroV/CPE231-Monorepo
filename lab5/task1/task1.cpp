#include <stdio.h>
#include <chrono>

struct Point {
    int x;
    int y;
};

Point P[20000];

void generate_dataset(struct Point P[], int n) {
    for (int i = 0; i < n; i++) {
        P[i].x = (int)(rand() % 100000);
        P[i].y = (int)(rand() % 100000);
    }
}

double ClosestPair_BruteForce(Point P[], int N, Point best_pair[]) {
    double min_dist = 1.7976931348623158e+308;

    for (int i = 0; i < N - 1; i++) {
        for (int j = i + 1; j < N; j++) {
            int dx = P[i].x - P[j].x;
            int dy = P[i].y - P[j].y;
            double dist = sqrt(dx * dx + dy * dy);

            if (dist < min_dist) {
                min_dist = dist;
                best_pair[0] = P[i];
                best_pair[1] = P[j];
            }
        }
    }

    return min_dist;
}

int main() {
    srand(6767);

    int test_sizes[] = { // โจทย์ขอ 𝑁 = 100, 1,000, 5,000, 10,000, 20,000
        50, 100,
        500, 1000, 
        2500, //5000,
        5000, //10000,
        10000, 20000
    };
    int test_counts = sizeof(test_sizes) / sizeof(test_sizes[0]);

    printf("%-10s | %-20s | %-20s | %-15s | %-5s, %-5s | %-5s, %-5s\n", "N", "C(N, 2)", "Duration (ms)", "Min Distance", "p1.x", "p1.y", "p2.x", "p2.y");
    printf("--------------------------------------------------------------------------------------------------------\n");

    for (int count = 0; count < test_counts; count++) {
        int n = test_sizes[count];
        generate_dataset(P, n);

        Point best_pair[2];

        auto start = std::chrono::high_resolution_clock::now();

        double min_dist = ClosestPair_BruteForce(P, n, best_pair);

        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double, std::milli> duration_ms = end - start;
        
        long long pairs = (long long)n * (n - 1) / 2;
        printf("%-10d | %-20lld | %-20.4f | %-15f | %-5d, %-5d | %-5d, %-5d\n", n, pairs, duration_ms.count(), min_dist, best_pair[0].x, best_pair[0].y, best_pair[1].x, best_pair[1].y);
    }

    return 0;
}