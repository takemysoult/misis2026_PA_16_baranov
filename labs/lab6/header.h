#ifndef LAB6_HEADER_H
#define LAB6_HEADER_H

const int ERROR_ARRAY_SIZE = 1;
const int ERROR_NULL_ARRAY = 2;
const int ERROR_NULL_FUNCTION = 3;

using unaryPredicate = bool (*)(int);
using binaryPredicate = bool (*)(int, int);


// a должен быть nullptr или выделен через new[], старая память освобождается
void read(int*& a, int& n);
int* create_array(int n, int val = 0);
void printArray(const int* a, int n);


// при нечетном n вставляет после центрального элемента
void insertMiddle(int*& a, int& n, int value);
// оставляет первые вхождения, порядок не меняется
void removeDuplicates(int*& a, int& n);


// массив должен быть отсортирован по возрастанию, возвращает индекс или -1
int binarySearch(const int* a, int n, int value);
bool checkElements(const int* a, int n, unaryPredicate condition);
// индекс i первой пары a[i], a[i + 1], где условие нарушено, или -1
int findViolation(const int* a, int n, binaryPredicate condition);

bool isZero(int x);
bool isEven(int x);
bool isPositive(int x);
bool areDifferent(int x, int y);
bool isNotGreater(int x, int y);
bool isLess(int x, int y);

#endif
