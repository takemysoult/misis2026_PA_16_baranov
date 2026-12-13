#if defined(_MSC_VER) && defined(_DEBUG)
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#endif
#include <iostream>
#include <stdexcept>
#include "header.h"

using namespace std;

int main() {
#if defined(_MSC_VER) && defined(_DEBUG)
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    cout << "LAB 13. RECURSIVE STRUCTURES\n";

    elem_list first = {1, nullptr};
    elem_list second = {2, nullptr};
    elem_list third = {2, nullptr};
    elem_list fourth = {3, nullptr};
    first.next = &second;
    second.next = &third;
    third.next = &fourth;
    elem_list* list = &first;

    cout << "\nRecursive list functions\n";
    cout << "length: " << list_length(list) << '\n';
    cout << "number of values 2: " << count_value(list, 2) << '\n';
    cout << boolalpha << "no values 5: " << not_contains(list, 5) << '\n';
    cout << "no values 2: " << not_contains(list, 2) << '\n';
    cout << "reverse: ";
    print_reverse(list);
    cout << "empty list: ";
    print_reverse(nullptr);

    int values[] = {0, 1, 2, 3, 4, 5, 6};
    tree* root = balanced_tree(values, 7);
    cout << "\nBalanced tree\n";
    print_tree(root);
    cout << "leaves: " << leaves_count(root) << '\n';
    cout << "zeros: " << zeros_count(root) << '\n';
    cout << "maximum: " << max_value(root) << '\n';
    cout << "depth: " << depth(root) << '\n';
    cout << "ordered: " << is_ordered(root) << '\n';

    tree* copy = copy_tree(root);
    cout << "copy is equal: " << equal_trees(root, copy) << '\n';
    cout << "copy has independent root: " << (root != copy) << '\n';
    copy->data = 10;
    cout << "equal after changing copy: " << equal_trees(root, copy) << '\n';

    tree* ordered = nullptr;
    insert_ordered(ordered, 3);
    insert_ordered(ordered, 1);
    insert_ordered(ordered, 4);
    insert_ordered(ordered, 2);
    insert_ordered(ordered, 4);
    cout << "\nSearch tree with duplicates\n";
    print_tree(ordered);
    cout << "ordered: " << is_ordered(ordered) << '\n';
    cout << "empty tree depth: " << depth(nullptr) << '\n';
    try {
        max_value(nullptr);
    } catch (const exception& error) {
        cout << "maximum of empty tree: " << error.what() << '\n';
    }

    cout << "\nEnter up to 3 values for get_tree: ";
    tree* entered = get_tree(3);
    print_tree(entered);
    cout << "entered tree leaves: " << leaves_count(entered) << '\n';

    delete_tree(entered);
    delete_tree(ordered);
    delete_tree(copy);
    delete_tree(root);
    cout << "roots are null: " << (entered == nullptr && ordered == nullptr &&
                                   copy == nullptr && root == nullptr) << '\n';
    return 0;
}
