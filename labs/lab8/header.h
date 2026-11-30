#ifndef LAB8_HEADER_H
#define LAB8_HEADER_H

const int MAX_ROWS = 10;
const int MAX_COLS = 10;
typedef int matrix[MAX_ROWS][MAX_COLS];

const int ERROR_MATRIX_SIZE = 1;
const int ERROR_NULL_MATRIX = 2;
const int ERROR_COLUMN = 3;
const int ERROR_EMPTY_MATRIX = 4;

void printMatrix(const matrix matr, int rows, int cols);
int countRowsWithZeros(const matrix matr, int rows, int cols);
void transposeSquare(matrix matr, int n);
bool isSymmetric(const matrix matr, int n);
// столбцы нумеруются с нуля
int maxInColumn(const matrix matr, int rows, int cols, int column);
bool hasOnesOnMainDiagonal(const matrix matr, int n);
bool hasZerosBelowMainDiagonal(const matrix matr, int n);

#endif
