#include <cstdlib>
#include <ctime>
#include <iostream>
#include <stdexcept>
#include "header.h"

int list_length(const elem_list* begin) {
    if (begin == nullptr) return 0;
    return 1 + list_length(begin->next);
}

int count_value(const elem_list* begin, elem_list::datatype x) {
    if (begin == nullptr) return 0;
    return (begin->data == x ? 1 : 0) + count_value(begin->next, x);
}

bool not_contains(const elem_list* begin, elem_list::datatype x) {
    if (begin == nullptr) return true;
    if (begin->data == x) return false;
    return not_contains(begin->next, x);
}

namespace {
    void print_reverse_values(const elem_list* begin) {
        if (begin == nullptr) return;
        print_reverse_values(begin->next);
        if (begin->next != nullptr) std::cout << ' ';
        std::cout << begin->data;
    }
}

void print_reverse(const elem_list* begin) {
    print_reverse_values(begin);
    std::cout << '\n';
}

void delete_list(elem_list*& begin) {
    if (begin == nullptr) return;
    delete_list(begin->next);
    delete begin;
    begin = nullptr;
}

tree* get_tree(std::size_t count) {
    tree* root = nullptr;
    tree::datatype x;
    std::size_t n = 0;
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    while (n < count && std::cin >> x) {
        insert(root, x);
        ++n;
    }
    return root;
}

void insert(tree*& root, tree::datatype x) {
    if (root == nullptr) {
        root = new tree;
        root->data = x;
        root->left = nullptr;
        root->right = nullptr;
    } else if (std::rand() % 2 == 0) {
        insert(root->left, x);
    } else {
        insert(root->right, x);
    }
}

void delete_tree(tree*& root) {
    if (root == nullptr) return;
    delete_tree(root->left);
    delete_tree(root->right);
    delete root;
    root = nullptr;
}

void print_tree(const tree* root, std::size_t space) {
    if (root == nullptr) return;
    print_tree(root->right, space + 1);
    for (std::size_t i = 0; i < space; ++i) std::cout << '\t';
    std::cout << root->data << '\n';
    print_tree(root->left, space + 1);
}

std::size_t leaves_count(const tree* root) {
    if (root == nullptr) return 0;
    if (root->left == nullptr && root->right == nullptr) return 1;
    return leaves_count(root->left) + leaves_count(root->right);
}

std::size_t zeros_count(const tree* root) {
    if (root == nullptr) return 0;
    return (root->data == 0 ? 1u : 0u) + zeros_count(root->left) + zeros_count(root->right);
}

tree::datatype max_value(const tree* root) {
    if (root == nullptr) throw std::runtime_error("tree is empty");
    tree::datatype result = root->data;
    if (root->left != nullptr) {
        tree::datatype leftMaximum = max_value(root->left);
        if (leftMaximum > result) result = leftMaximum;
    }
    if (root->right != nullptr) {
        tree::datatype rightMaximum = max_value(root->right);
        if (rightMaximum > result) result = rightMaximum;
    }
    return result;
}

std::size_t depth(const tree* root) {
    if (root == nullptr) return 0;
    std::size_t leftDepth = depth(root->left);
    std::size_t rightDepth = depth(root->right);
    return 1 + (leftDepth > rightDepth ? leftDepth : rightDepth);
}

namespace {
    tree* build_balanced(const tree::datatype* values, std::size_t count) {
        if (count == 0) return nullptr;
        std::size_t middle = count / 2;
        tree* root = new tree;
        root->data = values[middle];
        root->left = nullptr;
        root->right = nullptr;
        try {
            root->left = build_balanced(values, middle);
            root->right = build_balanced(values + middle + 1, count - middle - 1);
        } catch (...) {
            delete_tree(root);
            throw;
        }
        return root;
    }
}

tree* balanced_tree(const tree::datatype* values, std::size_t count) {
    if (count > 0 && values == nullptr)
        throw std::invalid_argument("values are null");
    return build_balanced(values, count);
}

void insert_ordered(tree*& root, tree::datatype x) {
    if (root == nullptr) {
        root = new tree;
        root->data = x;
        root->left = nullptr;
        root->right = nullptr;
    } else if (x < root->data) {
        insert_ordered(root->left, x);
    } else {
        insert_ordered(root->right, x);
    }
}

tree* copy_tree(const tree* root) {
    if (root == nullptr) return nullptr;
    tree* copy = new tree;
    copy->data = root->data;
    copy->left = nullptr;
    copy->right = nullptr;
    try {
        copy->left = copy_tree(root->left);
        copy->right = copy_tree(root->right);
    } catch (...) {
        delete_tree(copy);
        throw;
    }
    return copy;
}

bool equal_trees(const tree* first, const tree* second) {
    if (first == nullptr || second == nullptr) return first == second;
    return first->data == second->data &&
           equal_trees(first->left, second->left) &&
           equal_trees(first->right, second->right);
}

namespace {
    bool check_order(const tree* root, const tree*& previous) {
        if (root == nullptr) return true;
        if (!check_order(root->left, previous)) return false;
        if (previous != nullptr && previous->data > root->data) return false;
        previous = root;
        return check_order(root->right, previous);
    }
}

bool is_ordered(const tree* root) {
    const tree* previous = nullptr;
    return check_order(root, previous);
}
