#include <iostream>
#include "header.h"

using std::cin;
using std::cout;

namespace {
    void checkSize(int rows, int cols) {
        if (rows < 0 || cols < 0) throw ERROR_MATRIX_SIZE;
    }

    void checkMatrix(const double* const* m, int rows, int cols) {
        checkSize(rows, cols);
        if (m == nullptr && rows > 0) throw ERROR_NULL_MATRIX;
        for (int i = 0; i < rows; ++i) {
            if (m[i] == nullptr && cols > 0) throw ERROR_NULL_MATRIX;
        }
    }

    void copy_row(const double* source, double* destination, int cols) {
        for (int j = 0; j < cols; ++j) destination[j] = source[j];
    }
}

double** create_matrix(int rows, int cols) {
    checkSize(rows, cols);
    if (rows == 0) return nullptr;
    double** m = new double*[rows];
    int created = 0;
    try {
        for (; created < rows; ++created) {
            m[created] = new double[cols];
            for (int j = 0; j < cols; ++j) m[created][j] = 0;
        }
    } catch (...) {
        for (int i = 0; i < created; ++i) delete[] m[i];
        delete[] m;
        throw;
    }
    return m;
}

void read_new(double**& m, int& rows, int& cols) {
    delete_matrix(m, rows);
    rows = 0;
    cols = 0;
    int newRows = 0;
    int newCols = 0;
    cout << "matrix rows and columns: ";
    if (!(cin >> newRows >> newCols) || newRows <= 0 || newCols <= 0)
        throw ERROR_INPUT;

    double** result = create_matrix(newRows, newCols);
    for (int i = 0; i < newRows; ++i) {
        for (int j = 0; j < newCols; ++j) {
            cout << "m[" << i << "][" << j << "] = ";
            if (!(cin >> result[i][j])) {
                delete_matrix(result, newRows);
                throw ERROR_INPUT;
            }
        }
    }
    m = result;
    rows = newRows;
    cols = newCols;
}

void delete_matrix(double**& m, int rows) {
    if (rows < 0) throw ERROR_MATRIX_SIZE;
    if (m == nullptr) return;
    for (int i = 0; i < rows; ++i) delete[] m[i];
    delete[] m;
    m = nullptr;
}

void print_matrix(const double* const* m, int rows, int cols) {
    checkMatrix(m, rows, cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (j > 0) cout << '\t';
            cout << m[i][j];
        }
        cout << '\n';
    }
}

double diagonal_ratio(double** m, int n) {
    checkMatrix(m, n, n);
    if (n == 0) throw ERROR_EMPTY_MATRIX;
    double mainSum = 0;
    double secondarySum = 0;
    for (int i = 0; i < n; ++i) {
        mainSum += m[i][i];
        secondarySum += m[i][n - 1 - i];
    }
    if (secondarySum == 0) throw ERROR_ZERO_DENOMINATOR;
    return mainSum / secondarySum;
}

void add_min_positive_column(double**& m, int rows, int& cols) {
    checkMatrix(m, rows, cols);
    double** result = create_matrix(rows, cols + 1);
    for (int i = 0; i < rows; ++i) {
        copy_row(m[i], result[i], cols);
        double minimum = 0;
        for (int j = 0; j < cols; ++j) {
            if (m[i][j] > 0 && (minimum == 0 || m[i][j] < minimum))
                minimum = m[i][j];
        }
        result[i][cols] = minimum;
    }
    delete_matrix(m, rows);
    m = result;
    ++cols;
}

void insert_row(double**& m, int& rows, int cols, const double* new_row, int k) {
    checkMatrix(m, rows, cols);
    if (k < 0 || k > rows) throw ERROR_POSITION;
    if (new_row == nullptr && cols > 0) throw ERROR_NULL_MATRIX;
    double** result = create_matrix(rows + 1, cols);
    for (int i = 0; i < k; ++i) copy_row(m[i], result[i], cols);
    copy_row(new_row, result[k], cols);
    for (int i = k; i < rows; ++i) copy_row(m[i], result[i + 1], cols);
    delete_matrix(m, rows);
    m = result;
    ++rows;
}

void delete_row(double**& m, int& rows, int cols, int k) {
    checkMatrix(m, rows, cols);
    if (k < 0 || k >= rows) throw ERROR_POSITION;
    double** result = create_matrix(rows - 1, cols);
    for (int i = 0; i < k; ++i) copy_row(m[i], result[i], cols);
    for (int i = k + 1; i < rows; ++i) copy_row(m[i], result[i - 1], cols);
    delete_matrix(m, rows);
    m = result;
    --rows;
}

void delete_max_cross(double**& m, int& rows, int& cols) {
    checkMatrix(m, rows, cols);
    if (rows == 0 || cols == 0) throw ERROR_EMPTY_MATRIX;
    int maxRow = 0;
    int maxCol = 0;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (m[i][j] > m[maxRow][maxCol]) {
                maxRow = i;
                maxCol = j;
            }
        }
    }

    double** result = create_matrix(rows - 1, cols - 1);
    for (int i = 0, newI = 0; i < rows; ++i) {
        if (i == maxRow) continue;
        for (int j = 0, newJ = 0; j < cols; ++j) {
            if (j == maxCol) continue;
            result[newI][newJ] = m[i][j];
            ++newJ;
        }
        ++newI;
    }
    delete_matrix(m, rows);
    m = result;
    --rows;
    --cols;
}

void delete_rows_if(double**& m, int& rows, int cols, rowPredicate condition) {
    checkMatrix(m, rows, cols);
    if (condition == nullptr) throw ERROR_NULL_FUNCTION;
    int kept = 0;
    for (int i = 0; i < rows; ++i) {
        if (!condition(m[i], cols)) ++kept;
    }
    if (kept == rows) return;

    double** result = create_matrix(kept, cols);
    for (int i = 0, newI = 0; i < rows; ++i) {
        if (!condition(m[i], cols)) {
            copy_row(m[i], result[newI], cols);
            ++newI;
        }
    }
    delete_matrix(m, rows);
    m = result;
    rows = kept;
}

bool all_zeros(const double* row, int cols) {
    if (row == nullptr && cols > 0) throw ERROR_NULL_MATRIX;
    if (cols < 0) throw ERROR_MATRIX_SIZE;
    for (int j = 0; j < cols; ++j) {
        if (row[j] != 0) return false;
    }
    return true;
}

bool no_positive(const double* row, int cols) {
    if (row == nullptr && cols > 0) throw ERROR_NULL_MATRIX;
    if (cols < 0) throw ERROR_MATRIX_SIZE;
    for (int j = 0; j < cols; ++j) {
        if (row[j] > 0) return false;
    }
    return true;
}
