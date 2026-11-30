#if defined(_MSC_VER) && defined(_DEBUG)
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#endif
#include <iostream>
#include "header.h"

using namespace std;

void printErrorMessage(int error) {
    if (error == ERROR_MATRIX_SIZE) cout << "error: invalid matrix size\n";
    else if (error == ERROR_NULL_MATRIX) cout << "error: matrix or row is not set\n";
    else if (error == ERROR_ZERO_DENOMINATOR) cout << "error: secondary diagonal sum is zero\n";
    else if (error == ERROR_POSITION) cout << "error: invalid row position\n";
    else if (error == ERROR_NULL_FUNCTION) cout << "error: condition is not set\n";
    else if (error == ERROR_INPUT) cout << "error: invalid input\n";
    else if (error == ERROR_EMPTY_MATRIX) cout << "error: matrix is empty\n";
    else cout << "error: unknown error code " << error << '\n';
}

void fill_matrix(double** m, int rows, int cols, const double* values) {
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            m[i][j] = values[i * cols + j];
}

void show_matrix(const char* name, const double* const* m, int rows, int cols) {
    cout << name << " (" << rows << 'x' << cols << ")\n";
    print_matrix(m, rows, cols);
}

int main() {
#if defined(_MSC_VER) && defined(_DEBUG)
    _CrtMemState before;
    _CrtMemState after;
    _CrtMemState difference;
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
    _CrtMemCheckpoint(&before);
#endif
    {
        cout << "LAB 9. MATRICES IN DYNAMIC MEMORY\n";

        cout << "\n1. Read a new matrix\n";
        double** input = nullptr;
        int inputRows = 0;
        int inputCols = 0;
        try {
            read_new(input, inputRows, inputCols);
            show_matrix("entered matrix", input, inputRows, inputCols);
        } catch (int error) {
            printErrorMessage(error);
        }
        delete_matrix(input, inputRows);

        cout << "\n2. Delete matrix\n";
        double** temporary = create_matrix(2, 2);
        delete_matrix(temporary, 2);
        cout << "pointer after deletion is null: " << boolalpha << (temporary == nullptr) << '\n';

        cout << "\n3. Main / secondary diagonal sums\n";
        int squareSize = 3;
        double** square = create_matrix(squareSize, squareSize);
        double squareValues[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
        fill_matrix(square, 3, 3, squareValues);
        show_matrix("square", square, 3, 3);
        try {
            cout << "ratio = " << diagonal_ratio(square, 3) << '\n';
        } catch (int error) {
            printErrorMessage(error);
        }
        delete_matrix(square, squareSize);

        cout << "\n4. Add minimum positive element of each row\n";
        int rows = 3;
        int cols = 3;
        double** a = create_matrix(rows, cols);
        double values[] = {-2, 5, 3, -1, -4, -2, 7, 0, 2};
        fill_matrix(a, rows, cols, values);
        add_min_positive_column(a, rows, cols);
        show_matrix("result", a, rows, cols);
        delete_matrix(a, rows);

        cout << "\n5. Insert row at position 1\n";
        rows = 2;
        cols = 3;
        a = create_matrix(rows, cols);
        double smallValues[] = {1, 2, 3, 4, 5, 6};
        fill_matrix(a, rows, cols, smallValues);
        double newRow[] = {7, 8, 9};
        insert_row(a, rows, cols, newRow, 1);
        show_matrix("result", a, rows, cols);

        cout << "\n6. Delete row 0\n";
        delete_row(a, rows, cols, 0);
        show_matrix("result", a, rows, cols);
        delete_matrix(a, rows);

        cout << "\n7. Delete row and column through first maximum\n";
        rows = 3;
        cols = 4;
        a = create_matrix(rows, cols);
        double maxValues[] = {1, 2, 3, 4, 5, 6, 9, 8, 0, 9, 7, 6};
        fill_matrix(a, rows, cols, maxValues);
        show_matrix("before", a, rows, cols);
        delete_max_cross(a, rows, cols);
        show_matrix("after", a, rows, cols);
        delete_matrix(a, rows);

        cout << "\n8. Delete rows by condition\n";
        rows = 4;
        cols = 3;
        a = create_matrix(rows, cols);
        double conditionValues[] = {0, 0, 0, -1, -2, 0, 1, 2, 3, 0, -4, 0};
        fill_matrix(a, rows, cols, conditionValues);
        delete_rows_if(a, rows, cols, all_zeros);
        show_matrix("without zero rows", a, rows, cols);
        delete_rows_if(a, rows, cols, no_positive);
        show_matrix("also without non-positive rows", a, rows, cols);
        delete_matrix(a, rows);

        cout << "\nInvalid arguments\n";
        double** empty = nullptr;
        int emptyRows = 0;
        int emptyCols = 0;
        try {
            delete_max_cross(empty, emptyRows, emptyCols);
        } catch (int error) {
            printErrorMessage(error);
        }
    }
#if defined(_MSC_VER) && defined(_DEBUG)
    _CrtMemCheckpoint(&after);
    if (_CrtMemDifference(&difference, &before, &after))
        cout << "memory leak detected\n";
    else
        cout << "no memory leaks between heap snapshots\n";
#endif
    return 0;
}
