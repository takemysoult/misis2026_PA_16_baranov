#include "CppUnitTest.h"
#include "../header.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab12Tests
{
    elem_list* makeList(const int* values, int count)
    {
        elem_list* list = nullptr;
        for (int i = 0; i < count; ++i) add_last(list, values[i]);
        return list;
    }

    void assertList(const elem_list* list, const int* values, int count)
    {
        Assert::AreEqual(count, length(list));
        for (int i = 0; i < count; ++i)
        {
            Assert::IsNotNull(list);
            Assert::AreEqual(values[i], list->data);
            list = list->next;
        }
        Assert::IsNull(list);
    }

    bool isPositive(datatype value)
    {
        return value > 0;
    }

    TEST_CLASS(ListTests)
    {
    public:
        TEST_METHOD(ReadListPreservesInputOrder)
        {
            std::istringstream input("1 2 3");
            std::streambuf* old = std::cin.rdbuf(input.rdbuf());
            elem_list* list = read_list(3);
            std::cin.rdbuf(old);
            int values[] = {1, 2, 3};
            assertList(list, values, 3);
            delete_list(list);
            Assert::IsNull(list);
        }

        TEST_METHOD(ReadInvalidInputThrows)
        {
            std::istringstream input("1 x 3");
            std::streambuf* old = std::cin.rdbuf(input.rdbuf());
            Assert::ExpectException<std::runtime_error>([]() { read_list(3); });
            std::cin.rdbuf(old);
        }

        TEST_METHOD(EmptyAndSingleElement)
        {
            Assert::AreEqual(0, length(nullptr));
            Assert::IsNull(find(nullptr, 1));
            elem_list* list = nullptr;
            add_last(list, 5);
            Assert::AreEqual(5, first(list));
            Assert::AreEqual(1, length(list));
            delete_list(list);
        }

        TEST_METHOD(FirstOnEmptyThrows)
        {
            Assert::ExpectException<std::runtime_error>([]() { first(nullptr); });
        }

        TEST_METHOD(AddFirstAndLast)
        {
            elem_list* list = nullptr;
            elem_list* firstNode = add_first(list, 2);
            add_first(list, 1);
            elem_list* lastNode = add_last(list, 3);
            Assert::IsTrue(firstNode == list->next);
            Assert::IsTrue(lastNode == list->next->next);
            int values[] = {1, 2, 3};
            assertList(list, values, 3);
            delete_list(list);
        }

        TEST_METHOD(InsertBeforeHeadAndMiddle)
        {
            int source[] = {1, 3};
            elem_list* list = makeList(source, 2);
            insert_before(list, list, 0);
            insert_before(list, find(list, 3), 2);
            int values[] = {0, 1, 2, 3};
            assertList(list, values, 4);
            delete_list(list);
        }

        TEST_METHOD(InsertBeforeMissingThrows)
        {
            elem_list* list = nullptr;
            elem_list other = {1, nullptr};
            Assert::ExpectException<std::runtime_error>([&list, &other]() {
                insert_before(list, &other, 2);
            });
            Assert::ExpectException<std::invalid_argument>([&list]() {
                insert_before(list, nullptr, 2);
            });
        }

        TEST_METHOD(RemoveAfter)
        {
            int source[] = {1, 2, 3};
            elem_list* list = makeList(source, 3);
            remove_after(list);
            int values[] = {1, 3};
            assertList(list, values, 2);
            remove_after(list->next);
            remove_after(nullptr);
            assertList(list, values, 2);
            delete_list(list);
        }

        TEST_METHOD(InsertAfterFirstMatchingValue)
        {
            int source[] = {1, 2, 2, 4};
            elem_list* list = makeList(source, 4);
            insert_after_value(list, 2, 3);
            int values[] = {1, 2, 3, 2, 4};
            assertList(list, values, 5);
            delete_list(list);
        }

        TEST_METHOD(InsertAfterMissingValueThrows)
        {
            elem_list* list = nullptr;
            Assert::ExpectException<std::runtime_error>([&list]() {
                insert_after_value(list, 1, 2);
            });
        }

        TEST_METHOD(RemoveAllValues)
        {
            int source[] = {2, 1, 2, 3, 2};
            elem_list* list = makeList(source, 5);
            Assert::AreEqual(3, remove_all(list, 2));
            int values[] = {1, 3};
            assertList(list, values, 2);
            Assert::AreEqual(2, remove_all(list, 1));
            Assert::AreEqual(1, remove_all(list, 3));
            Assert::IsNull(list);
            Assert::AreEqual(0, remove_all(list, 3));
        }

        TEST_METHOD(CheckNonDecreasing)
        {
            int sortedSource[] = {1, 1, 2, 3};
            elem_list* sorted = makeList(sortedSource, 4);
            Assert::IsTrue(is_non_decreasing(sorted));
            Assert::IsTrue(is_non_decreasing(nullptr));
            sorted->next->data = 0;
            Assert::IsFalse(is_non_decreasing(sorted));
            delete_list(sorted);
        }

        TEST_METHOD(CheckCondition)
        {
            int source[] = {1, 2, 3};
            elem_list* list = makeList(source, 3);
            Assert::IsTrue(all_of(list, isPositive));
            list->next->data = 0;
            Assert::IsFalse(all_of(list, isPositive));
            Assert::IsTrue(all_of(nullptr, isPositive));
            Assert::ExpectException<std::invalid_argument>([&list]() {
                all_of(list, nullptr);
            });
            delete_list(list);
        }

        TEST_METHOD(Reverse)
        {
            int source[] = {1, 2, 3};
            elem_list* list = makeList(source, 3);
            elem_list* oldLast = list->next->next;
            reverse_list(list);
            Assert::IsTrue(list == oldLast);
            int values[] = {3, 2, 1};
            assertList(list, values, 3);
            reverse_list(list);
            assertList(list, source, 3);
            delete_list(list);
            reverse_list(list);
            Assert::IsNull(list);
        }

        TEST_METHOD(PrintEmptyAndNonEmpty)
        {
            std::ostringstream output;
            std::streambuf* old = std::cout.rdbuf(output.rdbuf());
            print(nullptr);
            elem_list* list = nullptr;
            add_last(list, 4);
            add_last(list, 5);
            print(list);
            std::cout.rdbuf(old);
            Assert::AreEqual("\n4 5\n", output.str().c_str());
            delete_list(list);
        }
    };
}
