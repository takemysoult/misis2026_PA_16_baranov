#ifndef LAB9_HEADER_H
#define LAB9_HEADER_H

const int ERROR_MATRIX_SIZE = 1;
const int ERROR_NULL_MATRIX = 2;
const int ERROR_ZERO_DENOMINATOR = 4;
const int ERROR_POSITION = 5;
const int ERROR_NULL_FUNCTION = 6;
const int ERROR_INPUT = 7;
const int ERROR_EMPTY_MATRIX = 8;

using rowPredicate = bool (*)(const double*, int);

double** create_matrix(int rows, int cols);
void read_new(double**& m, int& rows, int& cols);
void delete_matrix(double**& m, int rows);
void print_matrix(const double* const* m, int rows, int cols);

double diagonal_ratio(double** m, int n);
void add_min_positive_column(double**& m, int rows, int& cols);
// позиции строк нумеруются с нуля, k может быть равен rows
void insert_row(double**& m, int& rows, int cols, const double* new_row, int k);
void delete_row(double**& m, int& rows, int cols, int k);
void delete_max_cross(double**& m, int& rows, int& cols);
void delete_rows_if(double**& m, int& rows, int cols, rowPredicate condition);

bool all_zeros(const double* row, int cols);
bool no_positive(const double* row, int cols);

#endif
