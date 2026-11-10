#include <iostream>
#include "header.h"

using std::cout;

namespace {
    // пустой массив можно передавать и как nullptr
    void checkArray(const int* a, int n) {
        if (n < 0) throw ERROR_ARRAY_SIZE;
        if (a == nullptr && n > 0) throw ERROR_NULL_ARRAY;
    }

    int sign(int x) {
        if (x > 0) return 1;
        if (x < 0) return -1;
        return 0;
    }
}

void printArray(const int* a, int n) {
    checkArray(a, n);
    cout << '[';
    for (int i = 0; i < n; ++i) {
        if (i > 0) cout << ", ";
        cout << a[i];
    }
    cout << ']';
}

long long sumArray(const int* a, int n) {
    checkArray(a, n);
    long long sum = 0;
    for (int i = 0; i < n; ++i) sum += a[i];
    return sum;
}

void multiplyArrays(const int* a, const int* b, int* result, int n) {
    checkArray(a, n);
    checkArray(b, n);
    checkArray(result, n);
    for (int i = 0; i < n; ++i) result[i] = a[i] * b[i];
}

int findValue(const int* a, int n, int value) {
    checkArray(a, n);
    for (int i = 0; i < n; ++i) {
        if (a[i] == value) return i;
    }
    return -1;
}

void insertionSort(int* a, int n) {
    checkArray(a, n);
    for (int i = 1; i < n; ++i) {
        int current = a[i];
        int j = i - 1;
        // сдвигаем больших вправо, пока не найдем место для current
        while (j >= 0 && a[j] > current) {
            a[j + 1] = a[j];
            --j;
        }
        a[j + 1] = current;
    }
}

bool hasNoZeros(const int* a, int n) {
    return findValue(a, n, 0) == -1;
}

bool hasNoEqualNeighbours(const int* a, int n) {
    checkArray(a, n);
    for (int i = 0; i + 1 < n; ++i) {
        if (a[i] == a[i + 1]) return false;
    }
    return true;
}

bool checkElements(const int* a, int n, unaryPredicate condition) {
    checkArray(a, n);
    if (condition == nullptr) throw ERROR_NULL_FUNCTION;
    for (int i = 0; i < n; ++i) {
        if (!condition(a[i])) return false;
    }
    return true;
}

bool checkPairs(const int* a, int n, binaryPredicate condition) {
    checkArray(a, n);
    if (condition == nullptr) throw ERROR_NULL_FUNCTION;
    for (int i = 0; i + 1 < n; ++i) {
        if (!condition(a[i], a[i + 1])) return false;
    }
    return true;
}

bool isPositive(int x) {
    return x > 0;
}

bool isEven(int x) {
    return x % 2 == 0;
}

bool containsDigitFive(int x) {
    // через long long, чтобы минус у INT_MIN не переполнился
    long long value = x;
    if (value < 0) value = -value;
    do {
        if (value % 10 == 5) return true;
        value /= 10;
    } while (value != 0);
    return false;
}

bool haveDifferentSigns(int x, int y) {
    return sign(x) != sign(y);
}

bool haveSameSigns(int x, int y) {
    return sign(x) == sign(y);
}

bool isNotGreater(int x, int y) {
    return x <= y;
}
