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

    int *sendbuf = (int *)malloc((size_t)size * sizeof(int));
    int *recvbuf = (int *)malloc((size_t)size * sizeof(int));

    for (int i = 0; i < size; i++) {
        sendbuf[i] = rank * 10 + i;
        recvbuf[i] = -1;
    }
    recvbuf[rank] = sendbuf[rank];

    for (int j = 0; j < size; j++) {
        if (j == rank) {
            continue;
        }
        if (rank < j) {
            check(MPI_Send(&sendbuf[j], 1, MPI_INT, j, 300, MPI_COMM_WORLD));
            check(MPI_Recv(&recvbuf[j], 1, MPI_INT, j, 300, MPI_COMM_WORLD, MPI_STATUS_IGNORE));
        } else {
            check(MPI_Recv(&recvbuf[j], 1, MPI_INT, j, 300, MPI_COMM_WORLD, MPI_STATUS_IGNORE));
            check(MPI_Send(&sendbuf[j], 1, MPI_INT, j, 300, MPI_COMM_WORLD));
        }
    }

    int ok = 1;
    for (int i = 0; i < size; i++) {
        if (recvbuf[i] != i * 10 + rank) {
            ok = 0;
        }
    }

    printf("P%d received: [", rank);
    for (int i = 0; i < size; i++) {
        printf("%d", recvbuf[i]);
        if (i + 1 < size) {
            printf(", ");
        }
    }
    printf("] (%s)\n", ok ? "PASS" : "FAIL");

    free(sendbuf);
    free(recvbuf);

    check(MPI_Finalize());
    return 0;
}
