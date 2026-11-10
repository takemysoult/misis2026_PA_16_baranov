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
    cout << '\n';
}

void showSum(int caseNumber, const int* a, int n) {
    cout << caseNumber << ".\n";
    cout << "n = " << n << '\n';
    try {
        long long sum = sumArray(a, n);
        printLabeledArray("a", a, n);
        cout << "sumArray(a) = " << sum << '\n';
    } catch (int error) {
        printErrorMessage(error);
    }
}

void showFind(int caseNumber, const int* a, int n, int value) {
    cout << caseNumber << ".\n";
    printLabeledArray("a", a, n);
    cout << "value = " << value << '\n';
    cout << "findValue(a, value) = " << findValue(a, n, value) << '\n';
}

void showSort(int caseNumber, int* a, int n) {
    cout << caseNumber << ".\n";
    printLabeledArray("before", a, n);
    insertionSort(a, n);
    printLabeledArray("after", a, n);
}

void showProperties(int caseNumber, const int* a, int n) {
    cout << caseNumber << ".\n";
    printLabeledArray("a", a, n);
    cout << "hasNoZeros(a) = " << (hasNoZeros(a, n) ? "true" : "false") << '\n';
    cout << "hasNoEqualNeighbours(a) = " << (hasNoEqualNeighbours(a, n) ? "true" : "false") << '\n';
}

void showElementCondition(const char* name, const int* a, int n, unaryPredicate condition) {
    cout << "  " << name << ": " << (checkElements(a, n, condition) ? "true" : "false") << '\n';
}

void showPairCondition(const char* name, const int* a, int n, binaryPredicate condition) {
    cout << "  " << name << ": " << (checkPairs(a, n, condition) ? "true" : "false") << '\n';
}

void showPredicates(int caseNumber, const int* a, int n) {
    cout << caseNumber << ".\n";
    printLabeledArray("a", a, n);
    showElementCondition("all elements are positive", a, n, isPositive);
    showElementCondition("all elements are even", a, n, isEven);
    showElementCondition("all elements contain digit 5", a, n, containsDigitFive);
    showPairCondition("neighbours have different signs", a, n, haveDifferentSigns);
    showPairCondition("neighbours have same signs", a, n, haveSameSigns);
    showPairCondition("each element <= next", a, n, isNotGreater);
}

int main() {
    cout << "LAB 5. ONE-DIMENSIONAL ARRAYS\n";

    int numbers[] = {4, -2, 7, 0, 11};
    const int numbersSize = sizeof(numbers) / sizeof(numbers[0]);
    int single[] = {5};
    int large[] = {2147483647, 2147483647, 1};
    const int largeSize = sizeof(large) / sizeof(large[0]);

    cout << "\n***\nTask 1. Sum of elements\n";
    showSum(1, numbers, numbersSize);
    showSum(2, single, 1);
    showSum(3, large, largeSize);
    showSum(4, nullptr, 0);
    showSum(5, numbers, -1);

    cout << "\n***\nTask 2. Element-wise product\n";
    int first[] = {1, -2, 3, 0};
    int second[] = {5, 4, -3, 9};
    const int productSize = sizeof(first) / sizeof(first[0]);
    int product[productSize];
    multiplyArrays(first, second, product, productSize);
    cout << "1.\n";
    printLabeledArray("a", first, productSize);
    printLabeledArray("b", second, productSize);
    printLabeledArray("multiplyArrays(a, b)", product, productSize);

    cout << "\n***\nTask 3. Search for a value\n";
    int withRepeats[] = {3, 8, 1, 8, 5};
    const int repeatsSize = sizeof(withRepeats) / sizeof(withRepeats[0]);
    showFind(1, withRepeats, repeatsSize, 8);
    showFind(2, withRepeats, repeatsSize, 3);
    showFind(3, withRepeats, repeatsSize, 42);
    showFind(4, nullptr, 0, 1);

    cout << "\n***\nTask 4. Insertion sort\n";
    int unsorted[] = {7, 3, -1, 0, 2};
    int sorted[] = {1, 2, 3};
    int reversed[] = {5, 4, 3, 2, 1};
    int duplicates[] = {2, -5, 2, 0, -5};
    showSort(1, unsorted, 5);
    showSort(2, sorted, 3);
    showSort(3, reversed, 5);
    showSort(4, duplicates, 5);
    showSort(5, single, 1);

    cout << "\n***\nTask 5-6. No zeros, no equal neighbours\n";
    int noZeros[] = {1, 2, 1, 2};
    int withZero[] = {3, 0, 4};
    int equalNeighbours[] = {1, 5, 5, 2};
    showProperties(1, noZeros, 4);
    showProperties(2, withZero, 3);
    showProperties(3, equalNeighbours, 4);
    showProperties(4, nullptr, 0);

    cout << "\n***\nTask 7. Conditions passed as functions\n";
    int positiveEven[] = {2, 4, 8, 10};
    int withFives[] = {5, 15, 250, -51};
    int alternating[] = {-3, 4, -1, 6};
    showPredicates(1, positiveEven, 4);
    showPredicates(2, withFives, 4);
    showPredicates(3, alternating, 4);
    cout << "4.\n";
    try {
        bool result = checkElements(positiveEven, 4, nullptr);
        cout << "result = " << result << '\n';
    } catch (int error) {
        printErrorMessage(error);
    }

    return 0;
}
