#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <climits>
#include <cstdlib>
#include <iomanip>
using namespace std;

int main(int argc, char** argv) {

    long long n = (argc > 1) ? atoll(argv[1]) : 50000000LL;

    vector<int> a(n);

    mt19937 gen(42);
    uniform_int_distribution<int> dist(0, 1000000);

    for (auto &x : a)
        x = dist(gen);

    long long sum = 0;
    int mn = INT_MAX, mx = INT_MIN;

    auto t1 = chrono::high_resolution_clock::now();

    for (long long i = 0; i < n; i++) {
        sum += a[i];

        if (a[i] < mn) mn = a[i];
        if (a[i] > mx) mx = a[i];
    }

    double avg = (double)sum / n;

    auto t2 = chrono::high_resolution_clock::now();

    double time = chrono::duration<double>(t2 - t1).count();

    cout << fixed << setprecision(4);

    cout << "Sequential | n=" << n
         << " | sum=" << sum
         << " | avg=" << avg
         << " | min=" << mn
         << " | max=" << mx
         << " | time=" << time << " s\n";

}
