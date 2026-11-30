#include "CppUnitTest.h"
#include "../header.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab9Tests
{
    double** makeMatrix(int rows, int cols, const double* values)
    {
        double** m = create_matrix(rows, cols);
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                m[i][j] = values[i * cols + j];
        return m;
    }

    void assertMatrix(const double* const* actual, int rows, int cols, const double* expected)
    {
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                Assert::AreEqual(expected[i * cols + j], actual[i][j], 0.000001);
    }

    TEST_CLASS(DynamicMatrixTests)
    {
    public:
        TEST_METHOD(CreateAndDelete)
        {
            double** m = create_matrix(2, 3);
            for (int i = 0; i < 2; ++i)
                for (int j = 0; j < 3; ++j)
                    Assert::AreEqual(0.0, m[i][j], 0.000001);
            delete_matrix(m, 2);
            Assert::IsTrue(m == nullptr);
            Assert::IsTrue(create_matrix(0, 3) == nullptr);
        }

        TEST_METHOD(InvalidSizeThrows)
        {
            Assert::ExpectException<int>([]() { create_matrix(-1, 2); });
        }

        TEST_METHOD(DiagonalRatio)
        {
            double values[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
            double** m = makeMatrix(3, 3, values);
            Assert::AreEqual(1.0, diagonal_ratio(m, 3), 0.000001);
            delete_matrix(m, 3);
        }

        TEST_METHOD(ZeroSecondaryDiagonalThrows)
        {
            double values[] = {1, 1, -1, 1};
            double** m = makeMatrix(2, 2, values);
            Assert::ExpectException<int>([&m]() { diagonal_ratio(m, 2); });
            delete_matrix(m, 2);
        }

        TEST_METHOD(AddMinimumPositiveColumn)
        {
            double values[] = {-2, 5, 3, -1, -4, -2, 7, 0, 2};
            double expected[] = {-2, 5, 3, 3, -1, -4, -2, 0, 7, 0, 2, 2};
            double** m = makeMatrix(3, 3, values);
            int cols = 3;
            add_min_positive_column(m, 3, cols);
            Assert::AreEqual(4, cols);
            assertMatrix(m, 3, cols, expected);
            delete_matrix(m, 3);
        }

        TEST_METHOD(InsertRowMiddle)
        {
            double values[] = {1, 2, 3, 4, 5, 6};
            double row[] = {7, 8, 9};
            double expected[] = {1, 2, 3, 7, 8, 9, 4, 5, 6};
            double** m = makeMatrix(2, 3, values);
            int rows = 2;
            insert_row(m, rows, 3, row, 1);
            Assert::AreEqual(3, rows);
            assertMatrix(m, rows, 3, expected);
            delete_matrix(m, rows);
        }

        TEST_METHOD(InsertRowAtEdges)
        {
            double values[] = {1, 2};
            double first[] = {3, 4};
            double last[] = {5, 6};
            double** m = makeMatrix(1, 2, values);
            int rows = 1;
            insert_row(m, rows, 2, first, 0);
            insert_row(m, rows, 2, last, rows);
            Assert::AreEqual(3, rows);
            Assert::AreEqual(3.0, m[0][0], 0.000001);
            Assert::AreEqual(1.0, m[1][0], 0.000001);
            Assert::AreEqual(5.0, m[2][0], 0.000001);
            delete_matrix(m, rows);
        }

        TEST_METHOD(DeleteRow)
        {
            double values[] = {1, 2, 3, 4, 5, 6};
            double expected[] = {1, 2, 5, 6};
            double** m = makeMatrix(3, 2, values);
            int rows = 3;
            delete_row(m, rows, 2, 1);
            Assert::AreEqual(2, rows);
            assertMatrix(m, rows, 2, expected);
            delete_matrix(m, rows);
        }

        TEST_METHOD(DeleteOnlyRow)
        {
            double values[] = {1, 2};
            double** m = makeMatrix(1, 2, values);
            int rows = 1;
            delete_row(m, rows, 2, 0);
            Assert::AreEqual(0, rows);
            Assert::IsTrue(m == nullptr);
        }

        TEST_METHOD(DeleteFirstMaximumCross)
        {
            double values[] = {1, 2, 3, 4, 5, 6, 9, 8, 0, 9, 7, 6};
            double expected[] = {1, 2, 4, 0, 9, 6};
            double** m = makeMatrix(3, 4, values);
            int rows = 3;
            int cols = 4;
            delete_max_cross(m, rows, cols);
            Assert::AreEqual(2, rows);
            Assert::AreEqual(3, cols);
            assertMatrix(m, rows, cols, expected);
            delete_matrix(m, rows);
        }

        TEST_METHOD(DeleteRowsByPredicates)
        {
            double values[] = {0, 0, 0, -1, -2, 0, 1, 2, 3, 0, -4, 0};
            double** m = makeMatrix(4, 3, values);
            int rows = 4;
            delete_rows_if(m, rows, 3, all_zeros);
            Assert::AreEqual(3, rows);
            delete_rows_if(m, rows, 3, no_positive);
            Assert::AreEqual(1, rows);
            Assert::AreEqual(1.0, m[0][0], 0.000001);
            delete_matrix(m, rows);
        }

        TEST_METHOD(DeleteAllRows)
        {
            double values[] = {0, 0, 0, 0};
            double** m = makeMatrix(2, 2, values);
            int rows = 2;
            delete_rows_if(m, rows, 2, all_zeros);
            Assert::AreEqual(0, rows);
            Assert::IsTrue(m == nullptr);
        }

        TEST_METHOD(InvalidArgumentsThrow)
        {
            double values[] = {1, 2};
            double** m = makeMatrix(1, 2, values);
            int rows = 1;
            Assert::ExpectException<int>([&]() { insert_row(m, rows, 2, values, 2); });
            Assert::ExpectException<int>([&]() { delete_row(m, rows, 2, -1); });
            Assert::ExpectException<int>([&]() { delete_rows_if(m, rows, 2, nullptr); });
            delete_matrix(m, rows);
        }
    };
}
