#if defined(_MSC_VER) && defined(_DEBUG)
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#endif
#include <iostream>
#include "header.h"
using namespace std;

void printErrorMessage(int error) {
    if (error == ERROR_ARRAY_SIZE) cout << "error: array size is negative\n";
    else if (error == ERROR_NULL_ARRAY) cout << "error: array is not set\n";
    else if (error == ERROR_NULL_FUNCTION) cout << "error: condition function is not set\n";
    else cout << "error: unknown error code " << error << '\n';
}

void printLabeledArray(const char* name, const int* a, int n) {
    cout << name << " = ";
    printArray(a, n);
    cout << " (n = " << n << ")\n";
}

void showCreate(int caseNumber, int n, int val) {
    cout << caseNumber << ".\n";
    cout << "n = " << n << ", val = " << val << '\n';
    try {
        int* a = create_array(n, val);
        printLabeledArray("create_array(n, val)", a, n);
        delete[] a;
    } catch (int error) {
        printErrorMessage(error);
    }
}

void showInsert(int caseNumber, const int* source, int n, int value) {
    cout << caseNumber << ".\n";
    int* a = create_array(n);
    for (int i = 0; i < n; ++i) a[i] = source[i];
    printLabeledArray("before", a, n);
    cout << "value = " << value << '\n';
    insertMiddle(a, n, value);
    printLabeledArray("after", a, n);
    delete[] a;
}

void showRemoveDuplicates(int caseNumber, const int* source, int n) {
    cout << caseNumber << ".\n";
    int* a = create_array(n);
    for (int i = 0; i < n; ++i) a[i] = source[i];
    printLabeledArray("before", a, n);
    removeDuplicates(a, n);
    printLabeledArray("after", a, n);
    delete[] a;
}

void showBinarySearch(int caseNumber, const int* a, int n, int value) {
    cout << caseNumber << ".\n";
    printLabeledArray("a", a, n);
    cout << "value = " << value << '\n';
    cout << "binarySearch(a, value) = " << binarySearch(a, n, value) << '\n';
}

void showElementCondition(const char* name, const int* a, int n, unaryPredicate condition) {
    cout << "  " << name << ": " << (checkElements(a, n, condition) ? "true" : "false") << '\n';
}

void showPairCondition(const char* name, const int* a, int n, binaryPredicate condition) {
    cout << "  " << name << ": " << findViolation(a, n, condition) << '\n';
}

int main() {
#if defined(_MSC_VER) && defined(_DEBUG)
    // в Debug сборке VS после выхода из main напишет в Output все утечки
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    cout << "LAB 6. ARRAYS IN DYNAMIC MEMORY\n";

    cout << "\n***\nTask 2. read(a, n)\n";
    int* input = nullptr;
    int inputSize = 0;
    read(input, inputSize);
    printLabeledArray("entered array", input, inputSize);
    delete[] input;

    cout << "\n***\nTask 3. create_array(n, val)\n";
    showCreate(1, 4, 7);
    showCreate(2, 3, 0);
    showCreate(3, 0, 5);
    showCreate(4, -2, 1);

    cout << "\n***\nTask 4. Insert into the middle\n";
    int even[] = {1, 2, 3, 4};
    int odd[] = {1, 2, 3, 4, 5};
    int one[] = {8};
    showInsert(1, even, 4, 99);
    showInsert(2, odd, 5, 99);
    showInsert(3, one, 1, 99);
    showInsert(4, nullptr, 0, 99);

    cout << "\n***\nTask 5. Remove duplicates\n";
    int repeats[] = {3, 1, 3, 2, 1, 3};
    int sameValues[] = {7, 7, 7};
    int unique[] = {1, 2, 3};
    showRemoveDuplicates(1, repeats, 6);
    showRemoveDuplicates(2, sameValues, 3);
    showRemoveDuplicates(3, unique, 3);
    showRemoveDuplicates(4, nullptr, 0);

    cout << "\n***\nTask 6. Binary search\n";
    int* sorted = create_array(7);
    for (int i = 0; i < 7; ++i) sorted[i] = i * 3 - 6;
    showBinarySearch(1, sorted, 7, 3);
    showBinarySearch(2, sorted, 7, -6);
    showBinarySearch(3, sorted, 7, 12);
    showBinarySearch(4, sorted, 7, 4);
    showBinarySearch(5, nullptr, 0, 4);
    delete[] sorted;

    cout << "\n***\nTask 7. Check property of all elements\n";
    int* zeros = create_array(3, 0);
    int* evens = create_array(4, 2);
    evens[3] = -8;
    cout << "1.\n";
    printLabeledArray("a", zeros, 3);
    showElementCondition("all zero", zeros, 3, isZero);
    showElementCondition("all even", zeros, 3, isEven);
    showElementCondition("all positive", zeros, 3, isPositive);
    cout << "2.\n";
    printLabeledArray("a", evens, 4);
    showElementCondition("all zero", evens, 4, isZero);
    showElementCondition("all even", evens, 4, isEven);
    showElementCondition("all positive", evens, 4, isPositive);
    delete[] zeros;
    delete[] evens;

    cout << "\n***\nTask 8. Position where pair property breaks (-1 means never)\n";
    int pairsSource[] = {1, 3, 3, 5, 4};
    int* pairs = create_array(5);
    for (int i = 0; i < 5; ++i) pairs[i] = pairsSource[i];
    cout << "1.\n";
    printLabeledArray("a", pairs, 5);
    showPairCondition("no equal neighbours", pairs, 5, areDifferent);
    showPairCondition("non-decreasing", pairs, 5, isNotGreater);
    showPairCondition("strictly increasing", pairs, 5, isLess);
    cout << "2.\n";
    try {
        int position = findViolation(pairs, 5, nullptr);
        cout << "position = " << position << '\n';
    } catch (int error) {
        printErrorMessage(error);
    }
    delete[] pairs;

    return 0;
}
