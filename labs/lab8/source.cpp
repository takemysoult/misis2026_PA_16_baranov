#include <iostream>
#include "header.h"

using std::cout;

namespace {
    void checkRectangular(const matrix matr, int rows, int cols) {
        if (rows < 0 || cols < 0 || rows > MAX_ROWS || cols > MAX_COLS)
            throw ERROR_MATRIX_SIZE;
        if (matr == nullptr && rows > 0 && cols > 0) throw ERROR_NULL_MATRIX;
    }

    void checkSquare(const matrix matr, int n) {
        checkRectangular(matr, n, n);
    }
}

void printMatrix(const matrix matr, int rows, int cols) {
    checkRectangular(matr, rows, cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (j > 0) cout << '\t';
            cout << matr[i][j];
        }
        cout << '\n';
    }
}

int countRowsWithZeros(const matrix matr, int rows, int cols) {
    checkRectangular(matr, rows, cols);
    int count = 0;
    for (int i = 0; i < rows; ++i) {
        bool hasZero = false;
        for (int j = 0; j < cols && !hasZero; ++j) {
            if (matr[i][j] == 0) hasZero = true;
        }
        if (hasZero) ++count;
    }
    return count;
}

void transposeSquare(matrix matr, int n) {
    checkSquare(matr, n);
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            int temp = matr[i][j];
            matr[i][j] = matr[j][i];
            matr[j][i] = temp;
        }
    }
}

bool isSymmetric(const matrix matr, int n) {
    checkSquare(matr, n);
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (matr[i][j] != matr[j][i]) return false;
        }
    }
    return true;
}

int maxInColumn(const matrix matr, int rows, int cols, int column) {
    checkRectangular(matr, rows, cols);
    if (column < 0 || column >= cols) throw ERROR_COLUMN;
    if (rows == 0) throw ERROR_EMPTY_MATRIX;
    int maximum = matr[0][column];
    for (int i = 1; i < rows; ++i) {
        if (matr[i][column] > maximum) maximum = matr[i][column];
    }
    return maximum;
}

bool hasOnesOnMainDiagonal(const matrix matr, int n) {
    checkSquare(matr, n);
    for (int i = 0; i < n; ++i) {
        if (matr[i][i] != 1) return false;
    }
    return true;
}

bool hasZerosBelowMainDiagonal(const matrix matr, int n) {
    checkSquare(matr, n);
    for (int i = 1; i < n; ++i) {
        for (int j = 0; j < i; ++j) {
            if (matr[i][j] != 0) return false;
        }
    }
    return true;
}
