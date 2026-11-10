#include "CppUnitTest.h"
#include "../header.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab6Tests
{
    int* makeArray(const int* source, int n)
    {
        int* a = create_array(n);
        for (int i = 0; i < n; ++i) a[i] = source[i];
        return a;
    }

    void assertArraysEqual(const int* expected, const int* actual, int n)
    {
        for (int i = 0; i < n; ++i)
            Assert::AreEqual(expected[i], actual[i]);
    }

    TEST_CLASS(CreateArrayTests)
    {
    public:
        TEST_METHOD(FilledWithValue)
        {
            int* a = create_array(4, 7);
            int expected[] = {7, 7, 7, 7};
            assertArraysEqual(expected, a, 4);
            delete[] a;
        }

        TEST_METHOD(DefaultValueIsZero)
        {
            int* a = create_array(3);
            int expected[] = {0, 0, 0};
            assertArraysEqual(expected, a, 3);
            delete[] a;
        }

        TEST_METHOD(ZeroSize)
        {
            Assert::IsTrue(create_array(0, 5) == nullptr);
        }

        TEST_METHOD(NegativeSizeThrows)
        {
            Assert::ExpectException<int>([]() { create_array(-1); });
        }
    };

    TEST_CLASS(InsertMiddleTests)
    {
    public:
        TEST_METHOD(EvenSize)
        {
            int source[] = {1, 2, 3, 4};
            int expected[] = {1, 2, 99, 3, 4};
            int n = 4;
            int* a = makeArray(source, n);
            insertMiddle(a, n, 99);
            Assert::AreEqual(5, n);
            assertArraysEqual(expected, a, n);
            delete[] a;
        }

        TEST_METHOD(OddSizeAfterCentral)
        {
            int source[] = {1, 2, 3, 4, 5};
            int expected[] = {1, 2, 3, 99, 4, 5};
            int n = 5;
            int* a = makeArray(source, n);
            insertMiddle(a, n, 99);
            Assert::AreEqual(6, n);
            assertArraysEqual(expected, a, n);
            delete[] a;
        }

        TEST_METHOD(SingleElement)
        {
            int source[] = {8};
            int expected[] = {8, 99};
            int n = 1;
            int* a = makeArray(source, n);
            insertMiddle(a, n, 99);
            Assert::AreEqual(2, n);
            assertArraysEqual(expected, a, n);
            delete[] a;
        }

        TEST_METHOD(EmptyArray)
        {
            int* a = nullptr;
            int n = 0;
            insertMiddle(a, n, 99);
            Assert::AreEqual(1, n);
            Assert::AreEqual(99, a[0]);
            delete[] a;
        }

        TEST_METHOD(InvalidArrayThrows)
        {
            Assert::ExpectException<int>([]() {
                int* a = nullptr;
                int n = 3;
                insertMiddle(a, n, 1);
            });
        }
    };

    TEST_CLASS(RemoveDuplicatesTests)
    {
    public:
        TEST_METHOD(KeepsFirstOccurrences)
        {
            int source[] = {3, 1, 3, 2, 1, 3};
            int expected[] = {3, 1, 2};
            int n = 6;
            int* a = makeArray(source, n);
            removeDuplicates(a, n);
            Assert::AreEqual(3, n);
            assertArraysEqual(expected, a, n);
            delete[] a;
        }

        TEST_METHOD(AllSame)
        {
            int source[] = {7, 7, 7};
            int n = 3;
            int* a = makeArray(source, n);
            removeDuplicates(a, n);
            Assert::AreEqual(1, n);
            Assert::AreEqual(7, a[0]);
            delete[] a;
        }

        TEST_METHOD(NoDuplicates)
        {
            int source[] = {1, -2, 3};
            int n = 3;
            int* a = makeArray(source, n);
            removeDuplicates(a, n);
            Assert::AreEqual(3, n);
            assertArraysEqual(source, a, n);
            delete[] a;
        }

        TEST_METHOD(EmptyArray)
        {
            int* a = nullptr;
            int n = 0;
            removeDuplicates(a, n);
            Assert::AreEqual(0, n);
            Assert::IsTrue(a == nullptr);
        }
    };

    TEST_CLASS(BinarySearchTests)
    {
    public:
        TEST_METHOD(FoundInMiddleAndEdges)
        {
            int a[] = {-6, -3, 0, 3, 6, 9, 12};
            Assert::AreEqual(3, binarySearch(a, 7, 3));
            Assert::AreEqual(0, binarySearch(a, 7, -6));
            Assert::AreEqual(6, binarySearch(a, 7, 12));
        }

        TEST_METHOD(NotFound)
        {
            int a[] = {-6, -3, 0, 3, 6};
            Assert::AreEqual(-1, binarySearch(a, 5, 4));
            Assert::AreEqual(-1, binarySearch(a, 5, -100));
            Assert::AreEqual(-1, binarySearch(a, 5, 100));
        }

        TEST_METHOD(SmallArrays)
        {
            int one[] = {5};
            Assert::AreEqual(0, binarySearch(one, 1, 5));
            Assert::AreEqual(-1, binarySearch(one, 1, 4));
            Assert::AreEqual(-1, binarySearch(nullptr, 0, 4));
        }
    };

    TEST_CLASS(PropertyTests)
    {
    public:
        TEST_METHOD(CheckElements)
        {
            int zeros[] = {0, 0, 0};
            int evens[] = {2, -8, 4};
            Assert::IsTrue(checkElements(zeros, 3, isZero));
            Assert::IsTrue(checkElements(zeros, 3, isEven));
            Assert::IsFalse(checkElements(zeros, 3, isPositive));
            Assert::IsFalse(checkElements(evens, 3, isZero));
            Assert::IsTrue(checkElements(evens, 3, isEven));
            Assert::IsTrue(checkElements(nullptr, 0, isPositive));
        }

        TEST_METHOD(FindViolation)
        {
            int a[] = {1, 3, 3, 5, 4};
            Assert::AreEqual(1, findViolation(a, 5, areDifferent));
            Assert::AreEqual(3, findViolation(a, 5, isNotGreater));
            Assert::AreEqual(1, findViolation(a, 5, isLess));
        }

        TEST_METHOD(NoViolation)
        {
            int a[] = {1, 2, 5, 9};
            int single[] = {4};
            Assert::AreEqual(-1, findViolation(a, 4, isLess));
            Assert::AreEqual(-1, findViolation(single, 1, areDifferent));
        }

        TEST_METHOD(NullConditionThrows)
        {
            int a[] = {1, 2};
            Assert::ExpectException<int>([&a]() { checkElements(a, 2, nullptr); });
            Assert::ExpectException<int>([&a]() { findViolation(a, 2, nullptr); });
        }
    };
}
