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
    int dim = 8;

    check(MPI_Init(&argc, &argv));
    check(MPI_Comm_rank(MPI_COMM_WORLD, &rank));
    check(MPI_Comm_size(MPI_COMM_WORLD, &size));

    if (dim % size != 0) {
        if (rank == 0) {
            printf("M must be divisible by p\n");
        }
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    int rows = dim / size;
    int mat[8][8];
    int vec[8];
    int out[8];

    if (rank == 0) {
        for (int i = 0; i < dim; i++) {
            vec[i] = i + 1;
            for (int j = 0; j < dim; j++) {
                mat[i][j] = i + j;
            }
        }
    }

    check(MPI_Bcast(vec, dim, MPI_INT, 0, MPI_COMM_WORLD));

    int *part = (int *)malloc((size_t)(rows * dim) * sizeof(int));
    int *local = (int *)malloc((size_t)rows * sizeof(int));

    check(MPI_Scatter(mat, rows * dim, MPI_INT, part, rows * dim, MPI_INT, 0, MPI_COMM_WORLD));

    for (int i = 0; i < rows; i++) {
        int sum = 0;
        for (int j = 0; j < dim; j++) {
            sum += part[i * dim + j] * vec[j];
        }
        local[i] = sum;
    }

    check(MPI_Gather(local, rows, MPI_INT, out, rows, MPI_INT, 0, MPI_COMM_WORLD));

    if (rank == 0) {
        int serial[8];
        int ok = 1;
        for (int i = 0; i < dim; i++) {
            int sum = 0;
            for (int j = 0; j < dim; j++) {
                sum += mat[i][j] * vec[j];
            }
            serial[i] = sum;
            if (serial[i] != out[i]) {
                ok = 0;
            }
        }

        printf("Parallel y: [");
        for (int i = 0; i < dim; i++) {
            printf("%d", out[i]);
            if (i + 1 < dim) {
                printf(", ");
            }
        }
        printf("]\n");

        printf("Serial   y: [");
        for (int i = 0; i < dim; i++) {
            printf("%d", serial[i]);
            if (i + 1 < dim) {
                printf(", ");
            }
        }
        printf("]\n");
        printf("Check: %s\n", ok ? "PASS" : "FAIL");
    }

    free(part);
    free(local);

    check(MPI_Finalize());
    return 0;
}
