#include <iostream>
#include "header.h"

using std::cin;
using std::cout;

namespace {
    void checkArray(const int* a, int n) {
        if (n < 0) throw ERROR_ARRAY_SIZE;
        if (a == nullptr && n > 0) throw ERROR_NULL_ARRAY;
    }
}

void read(int*& a, int& n) {
    delete[] a;
    a = nullptr;
    n = 0;
    int size = 0;
    cout << "array size: ";
    if (!(cin >> size) || size <= 0) {
        cout << "size must be a positive integer\n";
        return;
    }
    a = new int[size];
    for (int i = 0; i < size; ++i) {
        cout << "a[" << i << "] = ";
        if (!(cin >> a[i])) {
            cout << "element must be an integer\n";
            delete[] a;
            a = nullptr;
            return;
        }
    }
    n = size;
}

int* create_array(int n, int val) {
    if (n < 0) throw ERROR_ARRAY_SIZE;
    if (n == 0) return nullptr;
    int* a = new int[n];
    for (int i = 0; i < n; ++i) a[i] = val;
    return a;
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

void insertMiddle(int*& a, int& n, int value) {
    checkArray(a, n);
    int position = n / 2 + n % 2;
    int* result = new int[n + 1];
    for (int i = 0; i < position; ++i) result[i] = a[i];
    result[position] = value;
    for (int i = position; i < n; ++i) result[i + 1] = a[i];
    delete[] a;
    a = result;
    ++n;
}

void removeDuplicates(int*& a, int& n) {
    checkArray(a, n);
    int* unique = new int[n > 0 ? n : 1];
    int uniqueCount = 0;
    for (int i = 0; i < n; ++i) {
        bool seen = false;
        for (int j = 0; j < uniqueCount && !seen; ++j) {
            if (unique[j] == a[i]) seen = true;
        }
        if (!seen) unique[uniqueCount++] = a[i];
    }
    // переносим в массив точного размера, чтобы не держать лишнюю память
    int* result = uniqueCount > 0 ? new int[uniqueCount] : nullptr;
    for (int i = 0; i < uniqueCount; ++i) result[i] = unique[i];
    delete[] unique;
    delete[] a;
    a = result;
    n = uniqueCount;
}

int binarySearch(const int* a, int n, int value) {
    checkArray(a, n);
    int left = 0;
    int right = n - 1;
    while (left <= right) {
        // не (left + right) / 2, чтобы не было переполнения
        int middle = left + (right - left) / 2;
        if (a[middle] == value) return middle;
        if (a[middle] < value) left = middle + 1;
        else right = middle - 1;
    }
    return -1;
}

bool checkElements(const int* a, int n, unaryPredicate condition) {
    checkArray(a, n);
    if (condition == nullptr) throw ERROR_NULL_FUNCTION;
    for (int i = 0; i < n; ++i) {
        if (!condition(a[i])) return false;
    }
    return true;
}

int findViolation(const int* a, int n, binaryPredicate condition) {
    checkArray(a, n);
    if (condition == nullptr) throw ERROR_NULL_FUNCTION;
    for (int i = 0; i + 1 < n; ++i) {
        if (!condition(a[i], a[i + 1])) return i;
    }
    return -1;
}

bool isZero(int x) {
    return x == 0;
}

bool isEven(int x) {
    return x % 2 == 0;
}

bool isPositive(int x) {
    return x > 0;
}

bool areDifferent(int x, int y) {
    return x != y;
}

bool isNotGreater(int x, int y) {
    return x <= y;
}

bool isLess(int x, int y) {
    return x < y;
}
