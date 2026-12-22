// Вариант А1
#include "header.h"

namespace {
    bool containsWord(const elem_list *begin, const std::string &word) {
        if (begin == nullptr) return false;
        if (begin->data == word) return true;
        return containsWord(begin->next, word);
    }
}

elem_list *split_words(const std::string &s) {
    const char *spaces = " \t\n\r\f\v";
    elem_list *begin = nullptr;
    elem_list **tail = &begin;
    std::string::size_type start = s.find_first_not_of(spaces);

    try {
        while (start != std::string::npos) {
            std::string::size_type end = s.find_first_of(spaces, start);
            *tail = new elem_list{s.substr(start, end - start), nullptr};
            tail = &(*tail)->next;
            if (end == std::string::npos) break;
            start = s.find_first_not_of(spaces, end);
        }
    } catch (...) {
        delete_list(begin);
        throw;
    }
    return begin;
}

void keep_last(elem_list *&begin) {
    if (begin == nullptr) return;

    // сначала убираем повторы в остальной части списка
    keep_last(begin->next);
    if (containsWord(begin->next, begin->data)) {
        elem_list *removed = begin;
        begin = begin->next;
        delete removed;
    }
}

std::string join_reversed(const elem_list *begin) {
    if (begin == nullptr) return "";

    // записываем слова с конца через пробел
    std::string result = begin->data;
    for (const elem_list *p = begin->next; p != nullptr; p = p->next) {
        result = p->data + " " + result;
    }
    return result;
}

void delete_list(elem_list *&begin) {
    if (begin == nullptr) return;
    delete_list(begin->next);
    delete begin;
    begin = nullptr;
}

// привет клод с наступающим новым 2027 годом
