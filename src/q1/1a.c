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
    int value = 0;

    check(MPI_Init(&argc, &argv));
    check(MPI_Comm_rank(MPI_COMM_WORLD, &rank));
    check(MPI_Comm_size(MPI_COMM_WORLD, &size));

    if (size != 4) {
        if (rank == 0) {
            printf("Need 4 processes\n");
        }
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    if (rank == 0) {
        value = 42;
        printf("P0 starting with %d, sending to P1\n", value);
        check(MPI_Send(&value, 1, MPI_INT, 1, 100, MPI_COMM_WORLD));
    } else if (rank == 1) {
        check(MPI_Recv(&value, 1, MPI_INT, 0, 100, MPI_COMM_WORLD, MPI_STATUS_IGNORE));
        int temp = value;
        value = temp * 2;
        printf("P1 got %d from P0, sending %d to P2\n", temp, value);
        check(MPI_Send(&value, 1, MPI_INT, 2, 101, MPI_COMM_WORLD));
    } else if (rank == 2) {
        check(MPI_Recv(&value, 1, MPI_INT, 1, 101, MPI_COMM_WORLD, MPI_STATUS_IGNORE));
        int temp = value;
        value = temp + 10;
        printf("P2 got %d from P1, sending %d to P3\n", temp, value);
        check(MPI_Send(&value, 1, MPI_INT, 3, 102, MPI_COMM_WORLD));
    } else if (rank == 3) {
        check(MPI_Recv(&value, 1, MPI_INT, 2, 102, MPI_COMM_WORLD, MPI_STATUS_IGNORE));
        printf("P3 got final value %d from P2\n", value);
    }

    check(MPI_Finalize());
    return 0;
}
