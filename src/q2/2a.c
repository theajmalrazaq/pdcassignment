#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

void check(int err) {
    if (err != MPI_SUCCESS) {
        printf("MPI error\n");
        MPI_Abort(MPI_COMM_WORLD, err);
    }
}

int main(int argc, char *argv[]) {
    int rank = 0;
    int size = 0;
    long long total = 1000000;

    check(MPI_Init(&argc, &argv));
    check(MPI_Comm_rank(MPI_COMM_WORLD, &rank));
    check(MPI_Comm_size(MPI_COMM_WORLD, &size));

    if (total % size != 0) {
        if (rank == 0) {
            printf("N must be divisible by p\n");
        }
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    int chunk = (int)(total / size);
    int *arr = NULL;

    if (rank == 0) {
        arr = (int *)malloc((size_t)total * sizeof(int));
        for (long long i = 0; i < total; i++) {
            arr[i] = (int)(i + 1);
        }
    }

    int *part = (int *)malloc((size_t)chunk * sizeof(int));

    check(MPI_Barrier(MPI_COMM_WORLD));
    double start = MPI_Wtime();

    check(MPI_Scatter(arr, chunk, MPI_INT, part, chunk, MPI_INT, 0, MPI_COMM_WORLD));

    long long localsum = 0;
    for (int i = 0; i < chunk; i++) {
        localsum += part[i];
    }

    long long globalsum = 0;
    check(MPI_Reduce(&localsum, &globalsum, 1, MPI_LONG_LONG, MPI_SUM, 0, MPI_COMM_WORLD));

    double elapsed = MPI_Wtime() - start;

    if (rank == 0) {
        long long expected = total * (total + 1) / 2;
        printf("p = %d, sum = %lld, expected = %lld (%s)\n",
               size, globalsum, expected, (globalsum == expected) ? "PASS" : "FAIL");
        printf("Time: %.6f s\n", elapsed);
        free(arr);
    }

    free(part);

    check(MPI_Finalize());
    return 0;
}
