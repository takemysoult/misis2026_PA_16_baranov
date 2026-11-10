#include "CppUnitTest.h"
#include "../header.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab5Tests
{
    void assertArraysEqual(const int* expected, const int* actual, int n)
    {
        for (int i = 0; i < n; ++i)
            Assert::AreEqual(expected[i], actual[i]);
    }

    TEST_CLASS(SumTests)
    {
    public:
        TEST_METHOD(MixedNumbers)
        {
            int a[] = {4, -2, 7, 0, 11};
            Assert::AreEqual(20LL, sumArray(a, 5));
        }

        TEST_METHOD(SingleElement)
        {
            int a[] = {-9};
            Assert::AreEqual(-9LL, sumArray(a, 1));
        }

        TEST_METHOD(EmptyArray)
        {
            Assert::AreEqual(0LL, sumArray(nullptr, 0));
        }

        TEST_METHOD(NoIntOverflow)
        {
            int a[] = {2147483647, 2147483647, 1};
            Assert::AreEqual(4294967295LL, sumArray(a, 3));
        }

        TEST_METHOD(InvalidArgumentsThrow)
        {
            int a[] = {1, 2};
            Assert::ExpectException<int>([&a]() { sumArray(a, -1); });
            Assert::ExpectException<int>([]() { sumArray(nullptr, 3); });
        }
    };

    TEST_CLASS(MultiplyTests)
    {
    public:
        TEST_METHOD(MixedSigns)
        {
            int a[] = {1, -2, 3, 0};
            int b[] = {5, 4, -3, 9};
            int expected[] = {5, -8, -9, 0};
            int result[4];
            multiplyArrays(a, b, result, 4);
            assertArraysEqual(expected, result, 4);
        }

        TEST_METHOD(ResultCanBeFirstArray)
        {
            int a[] = {2, 3};
            int b[] = {4, 5};
            int expected[] = {8, 15};
            multiplyArrays(a, b, a, 2);
            assertArraysEqual(expected, a, 2);
        }

        TEST_METHOD(NullResultThrows)
        {
            int a[] = {1};
            Assert::ExpectException<int>([&a]() { multiplyArrays(a, a, nullptr, 1); });
        }
    };

    TEST_CLASS(FindTests)
    {
    public:
        TEST_METHOD(FirstOccurrence)
        {
            int a[] = {3, 8, 1, 8, 5};
            Assert::AreEqual(1, findValue(a, 5, 8));
        }

        TEST_METHOD(FirstAndLastPositions)
        {
            int a[] = {3, 8, 1, 8, 5};
            Assert::AreEqual(0, findValue(a, 5, 3));
            Assert::AreEqual(4, findValue(a, 5, 5));
        }

        TEST_METHOD(NotFound)
        {
            int a[] = {3, 8, 1};
            Assert::AreEqual(-1, findValue(a, 3, 42));
            Assert::AreEqual(-1, findValue(nullptr, 0, 42));
        }
    };

    TEST_CLASS(InsertionSortTests)
    {
    public:
        TEST_METHOD(Unsorted)
        {
            int a[] = {7, 3, -1, 0, 2};
            int expected[] = {-1, 0, 2, 3, 7};
            insertionSort(a, 5);
            assertArraysEqual(expected, a, 5);
        }

        TEST_METHOD(AlreadySorted)
        {
            int a[] = {1, 2, 3, 4};
            int expected[] = {1, 2, 3, 4};
            insertionSort(a, 4);
            assertArraysEqual(expected, a, 4);
        }

        TEST_METHOD(Reversed)
        {
            int a[] = {5, 4, 3, 2, 1};
            int expected[] = {1, 2, 3, 4, 5};
            insertionSort(a, 5);
            assertArraysEqual(expected, a, 5);
        }

        TEST_METHOD(Duplicates)
        {
            int a[] = {2, -5, 2, 0, -5};
            int expected[] = {-5, -5, 0, 2, 2};
            insertionSort(a, 5);
            assertArraysEqual(expected, a, 5);
        }

        TEST_METHOD(SingleAndEmpty)
        {
            int a[] = {9};
            insertionSort(a, 1);
            Assert::AreEqual(9, a[0]);
            insertionSort(nullptr, 0);
        }
    };

    TEST_CLASS(PropertyTests)
    {
    public:
        TEST_METHOD(NoZeros)
        {
            int good[] = {1, -2, 3};
            int bad[] = {3, 0, 4};
            int zeroAtEnd[] = {3, 4, 0};
            Assert::IsTrue(hasNoZeros(good, 3));
            Assert::IsFalse(hasNoZeros(bad, 3));
            Assert::IsFalse(hasNoZeros(zeroAtEnd, 3));
            Assert::IsTrue(hasNoZeros(nullptr, 0));
        }

        TEST_METHOD(NoEqualNeighbours)
        {
            int good[] = {1, 2, 1, 2};
            int bad[] = {1, 5, 5, 2};
            int badAtEnd[] = {1, 2, 3, 3};
            int single[] = {7};
            Assert::IsTrue(hasNoEqualNeighbours(good, 4));
            Assert::IsFalse(hasNoEqualNeighbours(bad, 4));
            Assert::IsFalse(hasNoEqualNeighbours(badAtEnd, 4));
            Assert::IsTrue(hasNoEqualNeighbours(single, 1));
        }
    };

    TEST_CLASS(PredicateTests)
    {
    public:
        TEST_METHOD(UnaryPredicates)
        {
            int positiveEven[] = {2, 4, 8, 10};
            int withNegative[] = {2, -4, 8};
            Assert::IsTrue(checkElements(positiveEven, 4, isPositive));
            Assert::IsTrue(checkElements(positiveEven, 4, isEven));
            Assert::IsFalse(checkElements(withNegative, 3, isPositive));
            Assert::IsTrue(checkElements(withNegative, 3, isEven));
        }

        TEST_METHOD(DigitFive)
        {
            int withFives[] = {5, 15, 250, -51};
            int withoutFive[] = {5, 15, 24};
            Assert::IsTrue(checkElements(withFives, 4, containsDigitFive));
            Assert::IsFalse(checkElements(withoutFive, 3, containsDigitFive));
            Assert::IsFalse(containsDigitFive(0));
        }

        TEST_METHOD(BinaryPredicates)
        {
            int alternating[] = {-3, 4, -1, 6};
            int sameSign[] = {3, 4, 1};
            int nonDecreasing[] = {1, 1, 2, 5};
            Assert::IsTrue(checkPairs(alternating, 4, haveDifferentSigns));
            Assert::IsFalse(checkPairs(alternating, 4, haveSameSigns));
            Assert::IsTrue(checkPairs(sameSign, 3, haveSameSigns));
            Assert::IsFalse(checkPairs(sameSign, 3, isNotGreater));
            Assert::IsTrue(checkPairs(nonDecreasing, 4, isNotGreater));
        }

        TEST_METHOD(ZeroHasOwnSign)
        {
            Assert::IsTrue(haveDifferentSigns(0, 5));
            Assert::IsTrue(haveDifferentSigns(0, -5));
            Assert::IsTrue(haveSameSigns(0, 0));
        }

        TEST_METHOD(EmptyArrayIsTrue)
        {
            Assert::IsTrue(checkElements(nullptr, 0, isPositive));
            Assert::IsTrue(checkPairs(nullptr, 0, isNotGreater));
        }

        TEST_METHOD(NullConditionThrows)
        {
            int a[] = {1, 2};
            Assert::ExpectException<int>([&a]() { checkElements(a, 2, nullptr); });
            Assert::ExpectException<int>([&a]() { checkPairs(a, 2, nullptr); });
        }
    };
}
