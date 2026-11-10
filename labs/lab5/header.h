#ifndef LAB5_HEADER_H
#define LAB5_HEADER_H

const int ERROR_ARRAY_SIZE = 1;
const int ERROR_NULL_ARRAY = 2;
const int ERROR_NULL_FUNCTION = 3;

using unaryPredicate = bool (*)(int);
using binaryPredicate = bool (*)(int, int);


void printArray(const int* a, int n);

long long sumArray(const int* a, int n);
// result[i] = a[i] * b[i]
void multiplyArrays(const int* a, const int* b, int* result, int n);
// индекс первого вхождения или -1
int findValue(const int* a, int n, int value);
void insertionSort(int* a, int n);
bool hasNoZeros(const int* a, int n);
bool hasNoEqualNeighbours(const int* a, int n);


// true, если условие выполняется для каждого элемента
bool checkElements(const int* a, int n, unaryPredicate condition);
// true, если условие выполняется для каждой пары соседей a[i], a[i + 1]
bool checkPairs(const int* a, int n, binaryPredicate condition);

bool isPositive(int x);
bool isEven(int x);
bool containsDigitFive(int x);
bool haveDifferentSigns(int x, int y);
bool haveSameSigns(int x, int y);
bool isNotGreater(int x, int y);

#endif
