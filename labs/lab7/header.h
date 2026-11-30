#ifndef LAB7_HEADER_H
#define LAB7_HEADER_H

const int ERROR_ARRAY_SIZE = 1;
const int ERROR_NULL_ARRAY = 2;
const int ERROR_NULL_FUNCTION = 3;
const int ERROR_RANGE = 4;
const int ERROR_EMPTY_RANGE = 5;
const int ERROR_NO_ZERO = 6;
const int ERROR_EMPTY_PART = 7;
const int ERROR_ZERO_DENOMINATOR = 8;

using unaryPredicate = bool (*)(int);

long long sumRecursive(const int* a, int length);
int countRecursive(const int* a, int length, unaryPredicate condition);
bool hasNoZerosRecursive(const int* a, int length);

// end указывает на элемент за последним элементом диапазона
int maxInRange(const int* beg, const int* end);
bool hasAlternatingSigns(const int* beg, const int* end);
// среднее до первого нуля делится на среднее после него
double ratioAroundZero(const int* a, int length);

bool isEven(int x);
bool isPositive(int x);

#endif
