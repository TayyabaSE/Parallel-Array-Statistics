# Parallel-Array-Statistics
Parallel Array Statistics in C++: computes sum, average, min and max of large arrays (10M–100M elements) using Sequential, OpenMP and MPI versions, with speedup and efficiency analysis.



# Parallel Array Statistics: Sequential, OpenMP and MPI

PDC Mini Project for **CS4203 – Parallel and Distributed Computing**
Riphah International University, Faculty of Computing

**Group Members:**
- Tayyaba Iqbal (SAP ID: 59806)
- Nayyab Razzaq (SAP ID: 61472)

**Instructor:** Ma'am Hira

## About
This project solves Problem 3: Parallel Array Statistics. It finds the sum,
average, minimum and maximum of a very large array of random integers
(0 to 1,000,000, generated with mt19937, seed 42). Tested on 10 million,
50 million and 100 million elements with 1, 2, 4 and 8 workers.

## Files
- `seq.cpp`: sequential baseline version
- `omp.cpp`: OpenMP version (parallel for with reduction, shared memory)
- `mpi.cpp`: MPI version (Bcast, Scatterv, Reduce, distributed memory)

## Key Results
- Best OpenMP speedup: 2.77 (50 million elements, 4 threads)
- MPI was slower than sequential because copying the array to all
  processes costs more than the small computation per element.

Full details are in the project report (PDC_PROJECT_Final.docx).
