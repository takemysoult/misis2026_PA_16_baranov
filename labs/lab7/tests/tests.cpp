#include "CppUnitTest.h"
#include "../header.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab7Tests
{
    TEST_CLASS(RecursiveTests)
    {
    public:
        TEST_METHOD(Sum)
        {
            int a[] = {4, -2, 7, 0, 11};
            Assert::AreEqual(20LL, sumRecursive(a, 5));
            Assert::AreEqual(0LL, sumRecursive(nullptr, 0));
        }

        TEST_METHOD(SumInvalidArguments)
        {
            int a[] = {1, 2};
            Assert::ExpectException<int>([&a]() { sumRecursive(a, -1); });
            Assert::ExpectException<int>([]() { sumRecursive(nullptr, 2); });
        }

        TEST_METHOD(CountByCondition)
        {
            int a[] = {4, -2, 7, 0, 11};
            Assert::AreEqual(3, countRecursive(a, 5, isEven));
            Assert::AreEqual(3, countRecursive(a, 5, isPositive));
            Assert::AreEqual(0, countRecursive(nullptr, 0, isEven));
        }

        TEST_METHOD(NullConditionThrows)
        {
            int a[] = {1};
            Assert::ExpectException<int>([&a]() { countRecursive(a, 1, nullptr); });
        }

        TEST_METHOD(NoZeros)
        {
            int withZero[] = {1, 2, 0, 3};
            int withoutZero[] = {1, -2, 3};
            Assert::IsFalse(hasNoZerosRecursive(withZero, 4));
            Assert::IsTrue(hasNoZerosRecursive(withoutZero, 3));
            Assert::IsTrue(hasNoZerosRecursive(nullptr, 0));
        }
    };

    TEST_CLASS(RangeTests)
    {
    public:
        TEST_METHOD(Maximum)
        {
            int a[] = {4, -2, 9, 7, 1};
            Assert::AreEqual(9, maxInRange(a, a + 5));
            Assert::AreEqual(4, maxInRange(a, a + 2));
            Assert::AreEqual(7, maxInRange(a + 3, a + 5));
        }

        TEST_METHOD(MaximumInvalidRange)
        {
            int a[] = {1, 2};
            Assert::ExpectException<int>([&a]() { maxInRange(a, a); });
            Assert::ExpectException<int>([&a]() { maxInRange(a + 2, a); });
        }

        TEST_METHOD(AlternatingSigns)
        {
            int good[] = {1, -2, 3, -4};
            int bad[] = {1, -2, -3, 4};
            Assert::IsTrue(hasAlternatingSigns(good, good + 4));
            Assert::IsFalse(hasAlternatingSigns(bad, bad + 4));
            Assert::IsTrue(hasAlternatingSigns(good, good + 1));
            Assert::IsTrue(hasAlternatingSigns(good, good));
        }

        TEST_METHOD(ZeroDoesNotAlternate)
        {
            int a[] = {1, 0, -2};
            Assert::IsFalse(hasAlternatingSigns(a, a + 3));
        }
    };

    TEST_CLASS(RatioTests)
    {
    public:
        TEST_METHOD(RegularCase)
        {
            int a[] = {2, 4, 0, 3, 6};
            Assert::AreEqual(2.0 / 3.0, ratioAroundZero(a, 5), 0.000001);
        }

        TEST_METHOD(OtherZerosAreRegularElements)
        {
            int a[] = {2, 0, 0, 4};
            Assert::AreEqual(1.0, ratioAroundZero(a, 4), 0.000001);
        }

        TEST_METHOD(NoZeroThrows)
        {
            int a[] = {1, 2, 3};
            Assert::ExpectException<int>([&a]() { ratioAroundZero(a, 3); });
        }

        TEST_METHOD(EmptyPartThrows)
        {
            int first[] = {0, 1, 2};
            int last[] = {1, 2, 0};
            Assert::ExpectException<int>([&first]() { ratioAroundZero(first, 3); });
            Assert::ExpectException<int>([&last]() { ratioAroundZero(last, 3); });
        }

        TEST_METHOD(ZeroAverageAfterThrows)
        {
            int a[] = {2, 4, 0, -3, 3};
            Assert::ExpectException<int>([&a]() { ratioAroundZero(a, 5); });
        }
    };
}
