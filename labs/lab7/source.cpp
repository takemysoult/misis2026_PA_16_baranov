#include "header.h"

namespace {
    void checkArray(const int* a, int length) {
        if (length < 0) throw ERROR_ARRAY_SIZE;
        if (a == nullptr && length > 0) throw ERROR_NULL_ARRAY;
    }

    void checkRange(const int* beg, const int* end) {
        if (beg == nullptr || end == nullptr) throw ERROR_NULL_ARRAY;
        if (beg > end) throw ERROR_RANGE;
    }

    long long sum(const int* a, int length) {
        if (length == 0) return 0;
        return a[0] + sum(a + 1, length - 1);
    }

    int count(const int* a, int length, unaryPredicate condition) {
        if (length == 0) return 0;
        return (condition(a[0]) ? 1 : 0) + count(a + 1, length - 1, condition);
    }

    bool noZeros(const int* a, int length) {
        if (length == 0) return true;
        return a[0] != 0 && noZeros(a + 1, length - 1);
    }
}

long long sumRecursive(const int* a, int length) {
    checkArray(a, length);
    return sum(a, length);
}

int countRecursive(const int* a, int length, unaryPredicate condition) {
    checkArray(a, length);
    if (condition == nullptr) throw ERROR_NULL_FUNCTION;
    return count(a, length, condition);
}

bool hasNoZerosRecursive(const int* a, int length) {
    checkArray(a, length);
    return noZeros(a, length);
}

int maxInRange(const int* beg, const int* end) {
    checkRange(beg, end);
    if (beg == end) throw ERROR_EMPTY_RANGE;
    int maximum = *beg;
    for (const int* p = beg + 1; p < end; ++p) {
        if (*p > maximum) maximum = *p;
    }
    return maximum;
}

bool hasAlternatingSigns(const int* beg, const int* end) {
    checkRange(beg, end);
    if (end - beg < 2) return true;
    for (const int* p = beg; p < end; ++p) {
        if (*p == 0) return false;
    }
    for (const int* p = beg + 1; p < end; ++p) {
        if ((*(p - 1) > 0) == (*p > 0)) return false;
    }
    return true;
}

double ratioAroundZero(const int* a, int length) {
    checkArray(a, length);
    int zero = 0;
    while (zero < length && a[zero] != 0) ++zero;
    if (zero == length) throw ERROR_NO_ZERO;
    if (zero == 0 || zero == length - 1) throw ERROR_EMPTY_PART;

    long long beforeSum = 0;
    long long afterSum = 0;
    for (int i = 0; i < zero; ++i) beforeSum += a[i];
    for (int i = zero + 1; i < length; ++i) afterSum += a[i];
    if (afterSum == 0) throw ERROR_ZERO_DENOMINATOR;

    int beforeCount = zero;
    int afterCount = length - zero - 1;
    return (beforeSum * 1.0 / beforeCount) / (afterSum * 1.0 / afterCount);
}

bool isEven(int x) {
    return x % 2 == 0;
}

bool isPositive(int x) {
    return x > 0;
}
