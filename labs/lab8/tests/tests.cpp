#include "CppUnitTest.h"
#include "../header.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab8Tests
{
    void assertMatricesEqual(const matrix expected, const matrix actual, int rows, int cols)
    {
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                Assert::AreEqual(expected[i][j], actual[i][j]);
    }

    TEST_CLASS(MatrixTests)
    {
    public:
        TEST_METHOD(CountRowsWithZeros)
        {
            matrix a = {
                {1, 0, 2},
                {3, 4, 5},
                {0, 0, 0},
                {6, 7, 0}
            };
            Assert::AreEqual(3, countRowsWithZeros(a, 4, 3));
            Assert::AreEqual(0, countRowsWithZeros(a, 1, 1));
            Assert::AreEqual(0, countRowsWithZeros(a, 0, 3));
        }

        TEST_METHOD(Transpose)
        {
            matrix actual = {
                {1, 2, 3},
                {4, 5, 6},
                {7, 8, 9}
            };
            matrix expected = {
                {1, 4, 7},
                {2, 5, 8},
                {3, 6, 9}
            };
            transposeSquare(actual, 3);
            assertMatricesEqual(expected, actual, 3, 3);
        }

        TEST_METHOD(TransposeSingleAndEmpty)
        {
            matrix a = {{7}};
            transposeSquare(a, 1);
            Assert::AreEqual(7, a[0][0]);
            transposeSquare(a, 0);
        }

        TEST_METHOD(Symmetry)
        {
            matrix symmetric = {
                {1, 2, 3},
                {2, 4, 5},
                {3, 5, 6}
            };
            matrix notSymmetric = {
                {1, 2},
                {3, 4}
            };
            Assert::IsTrue(isSymmetric(symmetric, 3));
            Assert::IsFalse(isSymmetric(notSymmetric, 2));
            Assert::IsTrue(isSymmetric(symmetric, 0));
        }

        TEST_METHOD(ColumnMaximum)
        {
            matrix a = {
                {1, 8, -2},
                {5, 3, 7},
                {-4, 6, 0}
            };
            Assert::AreEqual(5, maxInColumn(a, 3, 3, 0));
            Assert::AreEqual(8, maxInColumn(a, 3, 3, 1));
            Assert::AreEqual(7, maxInColumn(a, 3, 3, 2));
        }

        TEST_METHOD(InvalidColumnThrows)
        {
            matrix a = {{1}};
            Assert::ExpectException<int>([&a]() { maxInColumn(a, 1, 1, 1); });
            Assert::ExpectException<int>([&a]() { maxInColumn(a, 0, 1, 0); });
        }

        TEST_METHOD(DiagonalOnes)
        {
            matrix identity = {
                {1, 2},
                {3, 1}
            };
            Assert::IsTrue(hasOnesOnMainDiagonal(identity, 2));
            identity[1][1] = 0;
            Assert::IsFalse(hasOnesOnMainDiagonal(identity, 2));
        }

        TEST_METHOD(ZerosBelowDiagonal)
        {
            matrix upper = {
                {1, 2, 3},
                {0, 4, 5},
                {0, 0, 6}
            };
            Assert::IsTrue(hasZerosBelowMainDiagonal(upper, 3));
            upper[2][0] = 1;
            Assert::IsFalse(hasZerosBelowMainDiagonal(upper, 3));
        }

        TEST_METHOD(InvalidSizeThrows)
        {
            matrix a = {{1}};
            Assert::ExpectException<int>([&a]() { transposeSquare(a, -1); });
            Assert::ExpectException<int>([&a]() { countRowsWithZeros(a, 1, MAX_COLS + 1); });
        }
    };
}
