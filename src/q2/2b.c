#include <math.h>
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

void check(int err) {
    if (err != MPI_SUCCESS) {
        printf("MPI error\n");
        MPI_Abort(MPI_COMM_WORLD, err);
    }
}

int prime(int num) {
    if (num < 2) {
        return 0;
    }
    if (num == 2) {
        return 1;
    }
    if (num % 2 == 0) {
        return 0;
    }
    int limit = (int)sqrt((double)num);
    for (int i = 3; i <= limit; i += 2) {
        if (num % i == 0) {
            return 0;
        }
    }
    return 1;
}

int main(int argc, char *argv[]) {
    int rank = 0;
    int size = 0;
    int bounds[2] = {0, 0};

    check(MPI_Init(&argc, &argv));
    check(MPI_Comm_rank(MPI_COMM_WORLD, &rank));
    check(MPI_Comm_size(MPI_COMM_WORLD, &size));

    if (rank == 0) {
        if (argc < 3) {
            printf("Usage: %s a b\n", argv[0]);
            MPI_Abort(MPI_COMM_WORLD, 1);
        }
        bounds[0] = atoi(argv[1]);
        bounds[1] = atoi(argv[2]);
    }

    check(MPI_Bcast(bounds, 2, MPI_INT, 0, MPI_COMM_WORLD));

    int low = bounds[0];
    int high = bounds[1];
    int span = high - low + 1;
    int chunk = span / size;

    int start = low + rank * chunk;
    int stop = low + (rank + 1) * chunk - 1;
    if (rank == size - 1) {
        stop = high;
    }

    int local = 0;
    for (int num = start; num <= stop; num++) {
        if (prime(num)) {
            local++;
        }
    }

    int *counts = NULL;
    if (rank == 0) {
        counts = (int *)malloc((size_t)size * sizeof(int));
    }

    check(MPI_Gather(&local, 1, MPI_INT, counts, 1, MPI_INT, 0, MPI_COMM_WORLD));

    if (rank == 0) {
        int total = 0;
        for (int r = 0; r < size; r++) {
            printf("Process %d: local prime count = %d\n", r, counts[r]);
            total += counts[r];
        }
        printf("Total primes between %d and %d: %d\n", low, high, total);
        free(counts);
    }

    check(MPI_Finalize());
    return 0;
}
