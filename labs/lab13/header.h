#ifndef LAB13_HEADER_H
#define LAB13_HEADER_H

#include <cstddef>

struct elem_list {
    typedef int datatype;
    datatype data;
    elem_list* next;
};

int list_length(const elem_list* begin);
int count_value(const elem_list* begin, elem_list::datatype x);
bool not_contains(const elem_list* begin, elem_list::datatype x);
void print_reverse(const elem_list* begin);
void delete_list(elem_list*& begin);

struct tree {
    typedef int datatype;
    datatype data;
    tree* left;
    tree* right;
};

tree* get_tree(std::size_t count);
void insert(tree*& root, tree::datatype x);
void delete_tree(tree*& root);
void print_tree(const tree* root, std::size_t space = 0);
std::size_t leaves_count(const tree* root);
std::size_t zeros_count(const tree* root);
tree::datatype max_value(const tree* root);
std::size_t depth(const tree* root);
tree* balanced_tree(const tree::datatype* values, std::size_t count);
void insert_ordered(tree*& root, tree::datatype x);
tree* copy_tree(const tree* root);
bool equal_trees(const tree* first, const tree* second);
bool is_ordered(const tree* root);

#endif
