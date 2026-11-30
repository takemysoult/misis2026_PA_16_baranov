#include <iostream>
#include "header.h"

using namespace std;

void printArray(const int* a, int n) {
    cout << '[';
    for (int i = 0; i < n; ++i) {
        if (i > 0) cout << ", ";
        cout << a[i];
    }
    cout << ']';
}

void printErrorMessage(int error) {
    if (error == ERROR_ARRAY_SIZE) cout << "error: negative array size\n";
    else if (error == ERROR_NULL_ARRAY) cout << "error: array is not set\n";
    else if (error == ERROR_NULL_FUNCTION) cout << "error: condition is not set\n";
    else if (error == ERROR_RANGE) cout << "error: invalid range\n";
    else if (error == ERROR_EMPTY_RANGE) cout << "error: empty range\n";
    else if (error == ERROR_NO_ZERO) cout << "error: zero is not found\n";
    else if (error == ERROR_EMPTY_PART) cout << "error: part before or after zero is empty\n";
    else if (error == ERROR_ZERO_DENOMINATOR) cout << "error: average after zero is zero\n";
    else cout << "error: unknown error code " << error << '\n';
}

void showRatio(const int* a, int n) {
    printArray(a, n);
    cout << " -> ";
    try {
        cout << ratioAroundZero(a, n) << '\n';
    } catch (int error) {
        printErrorMessage(error);
    }
}

int main() {
    int a[] = {4, -2, 6, 0, 8, -10};
    int withoutZero[] = {1, 2, 3, 4};

    cout << "LAB 7. RECURSIVE ALGORITHMS FOR ARRAYS\n";
    cout << "\n1. Recursive sum\n";
    printArray(a, 6);
    cout << "\nsum = " << sumRecursive(a, 6) << '\n';
    cout << "empty array sum = " << sumRecursive(nullptr, 0) << '\n';

    cout << "\n2. Recursive count by condition\n";
    cout << "even = " << countRecursive(a, 6, isEven) << '\n';
    cout << "positive = " << countRecursive(a, 6, isPositive) << '\n';

    cout << "\n3. Recursive check for zero absence\n";
    cout << "with zero: " << boolalpha << hasNoZerosRecursive(a, 6) << '\n';
    cout << "without zero: " << hasNoZerosRecursive(withoutZero, 4) << '\n';
    cout << "empty: " << hasNoZerosRecursive(nullptr, 0) << '\n';

    cout << "\n4. Maximum in range\n";
    cout << "whole array: " << maxInRange(a, a + 6) << '\n';
    cout << "first three: " << maxInRange(a, a + 3) << '\n';
    cout << "last three: " << maxInRange(a + 3, a + 6) << '\n';

    cout << "\n5. Alternating signs\n";
    int alternating[] = {1, -2, 3, -4, 5};
    int notAlternating[] = {1, -2, -3, 4};
    cout << "alternating: " << hasAlternatingSigns(alternating, alternating + 5) << '\n';
    cout << "not alternating: " << hasAlternatingSigns(notAlternating, notAlternating + 4) << '\n';
    cout << "single element: " << hasAlternatingSigns(alternating, alternating + 1) << '\n';

    cout << "\n6. Ratio of averages around first zero\n";
    int normal[] = {2, 4, 0, 3, 6};
    int zeroAtStart[] = {0, 1, 2};
    int zeroAtEnd[] = {1, 2, 0};
    int zeroDenominator[] = {2, 4, 0, -3, 3};
    showRatio(normal, 5);
    showRatio(withoutZero, 4);
    showRatio(zeroAtStart, 3);
    showRatio(zeroAtEnd, 3);
    showRatio(zeroDenominator, 5);

    cout << "\nInvalid arguments\n";
    try {
        maxInRange(a, a);
    } catch (int error) {
        printErrorMessage(error);
    }
    try {
        countRecursive(a, 6, nullptr);
    } catch (int error) {
        printErrorMessage(error);
    }
    try {
        sumRecursive(a, -1);
    } catch (int error) {
        printErrorMessage(error);
    }

    return 0;
}
