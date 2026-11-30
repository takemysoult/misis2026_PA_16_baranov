#include <iostream>
#include "header.h"

using namespace std;

void printErrorMessage(int error) {
    if (error == ERROR_MATRIX_SIZE) cout << "error: invalid matrix size\n";
    else if (error == ERROR_NULL_MATRIX) cout << "error: matrix is not set\n";
    else if (error == ERROR_COLUMN) cout << "error: invalid column number\n";
    else if (error == ERROR_EMPTY_MATRIX) cout << "error: matrix has no rows\n";
    else cout << "error: unknown error code " << error << '\n';
}

int main() {
    matrix a = {
        {1, 2, 0, 4},
        {5, 6, 7, 8},
        {0, -3, 2, 1},
        {4, 5, 6, 7}
    };

    cout << "LAB 8. STATIC MATRICES\n";
    cout << "\nInitial matrix 4x4\n";
    printMatrix(a, 4, 4);

    cout << "\n1. Rows containing zeros: " << countRowsWithZeros(a, 4, 4) << '\n';
    cout << "In first three columns: " << countRowsWithZeros(a, 4, 3) << '\n';

    cout << "\n2. Transposed matrix\n";
    matrix transposed = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    transposeSquare(transposed, 3);
    printMatrix(transposed, 3, 3);

    cout << "\n3. Symmetry about main diagonal\n" << boolalpha;
    matrix symmetric = {
        {1, 2, 3},
        {2, 4, 5},
        {3, 5, 6}
    };
    cout << "transposed: " << isSymmetric(transposed, 3) << '\n';
    cout << "symmetric: " << isSymmetric(symmetric, 3) << '\n';
    cout << "empty: " << isSymmetric(symmetric, 0) << '\n';

    cout << "\n4. Maximum in column\n";
    cout << "column 0: " << maxInColumn(a, 4, 4, 0) << '\n';
    cout << "column 2: " << maxInColumn(a, 4, 4, 2) << '\n';
    cout << "column 3: " << maxInColumn(a, 4, 4, 3) << '\n';

    cout << "\n5. Ones on main diagonal\n";
    matrix identity = {
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1}
    };
    cout << "identity: " << hasOnesOnMainDiagonal(identity, 3) << '\n';
    cout << "initial: " << hasOnesOnMainDiagonal(a, 4) << '\n';

    cout << "\n6. Zeros below main diagonal\n";
    matrix upper = {
        {1, 2, 3},
        {0, 4, 5},
        {0, 0, 6}
    };
    cout << "upper triangular: " << hasZerosBelowMainDiagonal(upper, 3) << '\n';
    cout << "symmetric: " << hasZerosBelowMainDiagonal(symmetric, 3) << '\n';

    cout << "\nInvalid arguments\n";
    try {
        maxInColumn(a, 4, 4, 4);
    } catch (int error) {
        printErrorMessage(error);
    }
    try {
        transposeSquare(a, -1);
    } catch (int error) {
        printErrorMessage(error);
    }

    return 0;
}
