#include <iostream>
#include <vector>
#include <random>
#include <climits>
#include <cstdlib>
#include <iomanip>
#include <omp.h>
using namespace std;

int main(int argc, char** argv) {

    long long n = (argc > 1) ? atoll(argv[1]) : 50000000LL;

    int threads = (argc > 2) ? atoi(argv[2]) : 4;

    omp_set_num_threads(threads);

    vector<int> a(n);

    mt19937 gen(42);
    uniform_int_distribution<int> dist(0, 1000000);

    for (auto &x : a)
        x = dist(gen);

    long long sum = 0;
    int mn = INT_MAX, mx = INT_MIN;

    double t1 = omp_get_wtime();

    #pragma omp parallel for reduction(+:sum) reduction(min:mn) reduction(max:mx) schedule(static)

    for (long long i = 0; i < n; i++) {

        sum += a[i];

        if (a[i] < mn) mn = a[i];

        if (a[i] > mx) mx = a[i];
    }

    double avg = (double)sum / n;

    double t2 = omp_get_wtime();

    cout << fixed << setprecision(4);

    cout << "OpenMP | n=" << n
         << " | threads=" << threads
         << " | sum=" << sum
         << " | avg=" << avg
         << " | min=" << mn
         << " | max=" << mx
         << " | time=" << (t2 - t1) << " s\n";

}
