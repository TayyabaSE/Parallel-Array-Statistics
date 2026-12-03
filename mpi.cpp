#include <mpi.h>
#include <iostream>
#include <vector>
#include <random>
#include <climits>
#include <cstdlib>
#include <iomanip>
using namespace std;

int main(int argc, char** argv) {

    MPI_Init(&argc, &argv);

    int rank, size;

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    long long n = (argc > 1) ? atoll(argv[1]) : 50000000LL;

    MPI_Bcast(&n, 1, MPI_LONG_LONG, 0, MPI_COMM_WORLD);

    // Chunk sizes (remainder pehle ranks mein baant diya)

    vector<int> counts(size), displs(size);

    int base = n / size, rem = n % size, off = 0;

    for (int i = 0; i < size; i++) {

        counts[i] = base + (i < rem ? 1 : 0);

        displs[i] = off;

        off += counts[i];
    }

    vector<int> full;

    if (rank == 0) {

        // Sirf rank 0 data banata hai

        full.resize(n);

        mt19937 gen(42);

        uniform_int_distribution<int> dist(0, 1000000);

        for (auto &x : full)
            x = dist(gen);
    }

    vector<int> local(counts[rank]);

    MPI_Barrier(MPI_COMM_WORLD);

    double t1 = MPI_Wtime();

    // Data workers ko scatter

    MPI_Scatterv(
        full.data(),
        counts.data(),
        displs.data(),
        MPI_INT,
        local.data(),
        counts[rank],
        MPI_INT,
        0,
        MPI_COMM_WORLD
    );

    long long lsum = 0;

    int lmn = INT_MAX, lmx = INT_MIN;

    for (int x : local) {

        lsum += x;

        if (x < lmn) lmn = x;

        if (x > lmx) lmx = x;
    }

    cout << "Rank " << rank
         << " | elements=" << counts[rank]
         << " | partial sum=" << lsum
         << " | min=" << lmn
         << " | max=" << lmx << endl;

    // Partial results rank 0 par combine

    long long gsum = 0;

    int gmn = 0, gmx = 0;

    MPI_Reduce(
        &lsum, &gsum, 1,
        MPI_LONG_LONG, MPI_SUM,
        0, MPI_COMM_WORLD
    );

    MPI_Reduce(
        &lmn, &gmn, 1,
        MPI_INT, MPI_MIN,
        0, MPI_COMM_WORLD
    );

    MPI_Reduce(
        &lmx, &gmx, 1,
        MPI_INT, MPI_MAX,
        0, MPI_COMM_WORLD
    );

    double t2 = MPI_Wtime();

    if (rank == 0) {

        cout << fixed << setprecision(4);

        cout << "MPI | n=" << n
             << " | processes=" << size
             << " | sum=" << gsum
             << " | avg=" << (double)gsum / n
             << " | min=" << gmn
             << " | max=" << gmx
             << " | time=" << (t2 - t1) << " s\n";
    }

    MPI_Finalize();
}
