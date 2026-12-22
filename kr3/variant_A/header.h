#pragma once
#include <string>

struct elem_list {
    std::string data;
    elem_list *next;
};

elem_list *split_words(const std::string &s);
void keep_last(elem_list *&begin);
std::string join_reversed(const elem_list *begin);
void delete_list(elem_list *&begin);
