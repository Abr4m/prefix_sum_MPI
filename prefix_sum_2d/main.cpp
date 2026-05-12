#include <iostream>
#include <vector>
using namespace std;
const int N = 8;

// print helper
void printMatrix(const vector<int>& mat) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << mat[i * N + j] << "\t";
        }
        cout << endl;
    }
}

int main() {

    vector<int> A(N * N);
    for (int i = 0; i < N * N; i++) {
        A[i] = 1;  // example: all ones
    }

    cout << "Original Matrix:\n";
    printMatrix(A);

    for (int i = 0; i < N; i++) {
        for (int j = 1; j < N; j++) {

            A[i * N + j] += A[i * N + j - 1];
        }
    }
    for (int i = 1; i < N; i++) {
        for (int j = 0; j < N; j++) {

            A[i * N + j] += A[(i - 1) * N + j];
        }
    }

    cout << "\n2D Prefix Sum Result (Serial):\n";
    printMatrix(A);

    return 0;
}
