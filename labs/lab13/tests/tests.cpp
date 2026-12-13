#include "CppUnitTest.h"
#include "../header.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab13Tests
{
    elem_list* makeList(const int* values, int count)
    {
        if (count == 0) return nullptr;
        elem_list* list = new elem_list;
        list->data = values[0];
        list->next = nullptr;
        elem_list* last = list;
        for (int i = 1; i < count; ++i)
        {
            last->next = new elem_list;
            last = last->next;
            last->data = values[i];
            last->next = nullptr;
        }
        return list;
    }

    TEST_CLASS(ListTests)
    {
    public:
        TEST_METHOD(Length)
        {
            int values[] = {1, 2, 3};
            elem_list* list = makeList(values, 3);
            Assert::AreEqual(3, list_length(list));
            Assert::AreEqual(0, list_length(nullptr));
            delete_list(list);
            Assert::IsNull(list);
        }

        TEST_METHOD(CountValue)
        {
            int values[] = {2, 1, 2, 3, 2};
            elem_list* list = makeList(values, 5);
            Assert::AreEqual(3, count_value(list, 2));
            Assert::AreEqual(0, count_value(list, 5));
            Assert::AreEqual(0, count_value(nullptr, 2));
            delete_list(list);
        }

        TEST_METHOD(NotContains)
        {
            int values[] = {1, 2, 3};
            elem_list* list = makeList(values, 3);
            Assert::IsTrue(not_contains(list, 4));
            Assert::IsFalse(not_contains(list, 2));
            Assert::IsTrue(not_contains(nullptr, 2));
            delete_list(list);
        }

        TEST_METHOD(PrintReverse)
        {
            int values[] = {1, 2, 3};
            elem_list* list = makeList(values, 3);
            std::ostringstream output;
            std::streambuf* old = std::cout.rdbuf(output.rdbuf());
            print_reverse(list);
            print_reverse(nullptr);
            std::cout.rdbuf(old);
            Assert::AreEqual("3 2 1\n\n", output.str().c_str());
            delete_list(list);
        }
    };

    TEST_CLASS(TreeTests)
    {
    public:
        TEST_METHOD(GetTreeAndInsert)
        {
            std::istringstream input("4 2 6");
            std::streambuf* old = std::cin.rdbuf(input.rdbuf());
            tree* root = get_tree(3);
            std::cin.rdbuf(old);
            Assert::IsNotNull(root);
            Assert::AreEqual(4, root->data);
            Assert::IsTrue(depth(root) >= 1 && depth(root) <= 3);
            Assert::IsTrue(leaves_count(root) >= 1 && leaves_count(root) <= 3);
            delete_tree(root);
            Assert::IsNull(root);
            insert(root, 7);
            Assert::AreEqual(7, root->data);
            delete_tree(root);
        }

        TEST_METHOD(EmptyAndSingleNode)
        {
            Assert::AreEqual(static_cast<std::size_t>(0), leaves_count(nullptr));
            Assert::AreEqual(static_cast<std::size_t>(0), zeros_count(nullptr));
            Assert::AreEqual(static_cast<std::size_t>(0), depth(nullptr));
            Assert::IsNull(copy_tree(nullptr));
            Assert::IsTrue(equal_trees(nullptr, nullptr));
            Assert::IsTrue(is_ordered(nullptr));
            tree* root = balanced_tree(nullptr, 0);
            Assert::IsNull(root);
            insert_ordered(root, -5);
            Assert::AreEqual(-5, max_value(root));
            Assert::AreEqual(static_cast<std::size_t>(1), depth(root));
            delete_tree(root);
        }

        TEST_METHOD(MaximumOfEmptyThrows)
        {
            Assert::ExpectException<std::runtime_error>([]() { max_value(nullptr); });
        }

        TEST_METHOD(BalancedTreeProperties)
        {
            int values[] = {0, 1, 2, 3, 4, 5, 6};
            tree* root = balanced_tree(values, 7);
            Assert::AreEqual(3, root->data);
            Assert::AreEqual(1, root->left->data);
            Assert::AreEqual(5, root->right->data);
            Assert::AreEqual(static_cast<std::size_t>(3), depth(root));
            Assert::AreEqual(static_cast<std::size_t>(4), leaves_count(root));
            Assert::AreEqual(static_cast<std::size_t>(1), zeros_count(root));
            Assert::AreEqual(6, max_value(root));
            Assert::IsTrue(is_ordered(root));
            delete_tree(root);
        }

        TEST_METHOD(BalancedTreeRejectsNullValues)
        {
            Assert::ExpectException<std::invalid_argument>([]() { balanced_tree(nullptr, 2); });
        }

        TEST_METHOD(SearchTreeInsertion)
        {
            tree* root = nullptr;
            insert_ordered(root, 3);
            insert_ordered(root, 1);
            insert_ordered(root, 4);
            insert_ordered(root, 2);
            insert_ordered(root, 4);
            Assert::IsTrue(is_ordered(root));
            Assert::AreEqual(4, root->right->data);
            Assert::AreEqual(4, root->right->right->data);
            Assert::AreEqual(2, root->left->right->data);
            delete_tree(root);
        }

        TEST_METHOD(CopyIsIndependent)
        {
            int values[] = {1, 2, 3};
            tree* root = balanced_tree(values, 3);
            tree* copy = copy_tree(root);
            Assert::IsTrue(equal_trees(root, copy));
            Assert::IsTrue(root != copy);
            Assert::IsTrue(root->left != copy->left);
            copy->left->data = 9;
            Assert::IsFalse(equal_trees(root, copy));
            Assert::AreEqual(1, root->left->data);
            delete_tree(copy);
            delete_tree(root);
        }

        TEST_METHOD(EqualityChecksStructure)
        {
            tree* first = nullptr;
            tree* second = nullptr;
            insert_ordered(first, 2);
            insert_ordered(first, 1);
            insert_ordered(first, 3);
            insert_ordered(second, 2);
            insert_ordered(second, 3);
            insert_ordered(second, 1);
            Assert::IsFalse(equal_trees(first, second));
            Assert::IsFalse(equal_trees(first, nullptr));
            delete_tree(first);
            delete_tree(second);
        }

        TEST_METHOD(DetectUnorderedTree)
        {
            int values[] = {1, 2, 3};
            tree* root = balanced_tree(values, 3);
            root->left->data = 4;
            Assert::IsFalse(is_ordered(root));
            root->left->data = -10;
            root->right->data = -5;
            Assert::AreEqual(2, max_value(root));
            delete_tree(root);
        }
    };
}
