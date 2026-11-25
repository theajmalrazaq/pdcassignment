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

    check(MPI_Init(&argc, &argv));
    check(MPI_Comm_rank(MPI_COMM_WORLD, &rank));
    check(MPI_Comm_size(MPI_COMM_WORLD, &size));

    if (size < 2) {
        if (rank == 0) {
            printf("Need at least 2 processes\n");
        }
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    int next = (rank + 1) % size;
    int prev = (rank - 1 + size) % size;
    int sent = rank;
    int val = -1;

    if (rank % 2 == 0) {
        check(MPI_Send(&sent, 1, MPI_INT, next, 200, MPI_COMM_WORLD));
        check(MPI_Recv(&val, 1, MPI_INT, prev, 200, MPI_COMM_WORLD, MPI_STATUS_IGNORE));
    } else {
        check(MPI_Recv(&val, 1, MPI_INT, prev, 200, MPI_COMM_WORLD, MPI_STATUS_IGNORE));
        check(MPI_Send(&sent, 1, MPI_INT, next, 200, MPI_COMM_WORLD));
    }

    printf("Process %d: sent %d to P%d, received %d from P%d\n", rank, sent, next, val, prev);

    check(MPI_Finalize());
    return 0;
}
