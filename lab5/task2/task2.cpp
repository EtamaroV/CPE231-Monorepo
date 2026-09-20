#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

using Clock = chrono::steady_clock;

struct KnapsackResult {
    long long maxValue;
    uint64_t bestMask;
};

KnapsackResult knapsackExhaustive( const vector<int>& weights, const vector<int>& values, int N, int W){
    long long maxValue = 0;
    uint64_t bestMask = 0;

    uint64_t totalSubsets = 1ULL << N; // จำนวนสับเซตทั้งหมด 2^N

    for (uint64_t mask = 0; mask < totalSubsets; ++mask) {
        int currentWeight = 0;
        long long currentValue = 0;

        // ตรวจสอบสิ่งของทุกชิ้น
        for (int i = 0; i < N; ++i) {
            // ถ้าบิตตำแหน่งที่ i เป็น 1 แสดงว่าเลือกสิ่งของชิ้นที่ i
            if (mask & (1ULL << i)) {
                currentWeight += weights[i];
                currentValue += values[i];
            }
        }

        if (currentWeight <= W && currentValue > maxValue) {
            maxValue = currentValue;
            bestMask = mask;
        }
    }

    KnapsackResult result;
    result.maxValue = maxValue;
    result.bestMask = bestMask;

    return result;
}

int main() {
    vector<int> testSizes = {
        10, 15, 20, 22, 25, 28, 30
    };

    srand(1234);

    vector<int> allWeights(30);
    vector<int> allValues(30);

    for (int i = 0; i < 30; ++i) {
        allWeights[i] = 1 + rand() % 50;
        allValues[i] = 1 + rand() % 100;
    }

    cout << fixed << setprecision(6);
    // แสดงหัวตาราง
    cout << left
         << setw(10) << "N"
         << setw(25) << "Total subsets (2^N)"
         << setw(20) << "Time (seconds)"
         << "Status\n";

    cout << string(85, '-') << '\n'; //สร้างเส้นคั่น

    for (int N : testSizes) {
        // ใช้ข้อมูล N ชิ้นแรก [ตำแหน่งเริ่มต้น, ตำแหน่งสิ้นสุด)
        vector<int> weights( allWeights.begin(), allWeights.begin() + N);
        vector<int> values(allValues.begin(),allValues.begin() + N);

        int totalWeight = 0;

        for (int weight : weights) {
            totalWeight += weight;
        }

        int W = totalWeight / 2; // กำหนดความจุเป็นครึ่งหนึ่งของน้ำหนักรวม
        uint64_t totalSubsets = 1ULL << N;

        auto startTime = Clock::now();

        KnapsackResult result = knapsackExhaustive(weights, values, N, W);

        auto finishTime = Clock::now();

        double elapsedSeconds =
            chrono::duration<double>(
                finishTime - startTime
            ).count();

        cout << left
             << setw(10) << N
             << setw(25) << totalSubsets
             << setw(20) << elapsedSeconds
             << "Completed, max value = "
             << result.maxValue
             << '\n';
    }

    return 0;
}