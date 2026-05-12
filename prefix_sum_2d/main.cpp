#include <mpi.h>
#include <iostream>
#include <vector>
using namespace std;
const int N = 8; // Matrix size NxN

// Print matrix helper
void printMatrix(const vector<int>& mat, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << mat[i * n + j] << "\t";
        }
        cout << endl;
    }
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Ensure divisibility
    if (N % size != 0) {
        if (rank == 0) {
            cout << "Matrix size must be divisible by number of processes.\n";
        }

        MPI_Finalize();
        return 0;
    }

    int rows_per_proc = N / size;

    vector<int> A; // Full matrix (root only)

    // Local block for each process
    vector<int> local(rows_per_proc * N);

    //  ROOT ones initializes matrix
    if (rank == 0) {
        A.resize(N * N);
        for (int i = 0; i < N * N; i++) {
            A[i] = 1;
        }

        cout << "Original Matrix:\n";
        printMatrix(A, N);
        cout << endl;
    }

    //  Scatter rows
    MPI_Scatter(
        A.data(),                    // send buffer
        rows_per_proc * N,           // elements per process
        MPI_INT,

        local.data(),                // receive buffer
        rows_per_proc * N,
        MPI_INT,

        0,
        MPI_COMM_WORLD
    );

    // STEP 1: Horizontal Prefix Sum
    for (int i = 0; i < rows_per_proc; i++) {

        for (int j = 1; j < N; j++) {

            local[i * N + j] += local[i * N + j - 1];
        }
    }

    for (int i = 1; i < rows_per_proc; i++) {

        for (int j = 0; j < N; j++) {

            local[i * N + j] += local[(i - 1) * N + j];
        }
    }

    // STEP 3: Inter-process communication
    vector<int> prev_row(N, 0);
    vector<int> last_row(N, 0);

    if (rank != 0) {

        MPI_Recv(
            prev_row.data(),
            N,
            MPI_INT,

            rank - 1,
            0,

            MPI_COMM_WORLD,
            MPI_STATUS_IGNORE
        );

      for (int i = 0; i < rows_per_proc; i++) {

            for (int j = 0; j < N; j++) {

                local[i * N + j] += prev_row[j];
            }
        }
    }


    for (int j = 0; j < N; j++) {

        last_row[j] = local[(rows_per_proc - 1) * N + j];
    }

    if (rank != size - 1) {

        MPI_Send(
            last_row.data(),
            N,
            MPI_INT,

            rank + 1,
            0,

            MPI_COMM_WORLD
        );
    }

    // Gather final result
    if (rank == 0) {
        A.resize(N * N);
    }

    MPI_Gather(
        local.data(),
        rows_per_proc * N,
        MPI_INT,

        A.data(),
        rows_per_proc * N,
        MPI_INT,
        0,
        MPI_COMM_WORLD
    );

    //  Print final result
    if (rank == 0) {
        cout << "2D Prefix Sum Result:\n";
        printMatrix(A, N);
    }
    MPI_Finalize();
    return 0;
}
