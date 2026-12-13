#include <iostream>
#include <stdexcept>
#include "header.h"

elem_list* read_list(int count) {
    if (count < 0) throw std::invalid_argument("list length cannot be negative");
    elem_list* begin = nullptr;
    elem_list** tail = &begin;
    try {
        for (int i = 0; i < count; ++i) {
            datatype value;
            if (!(std::cin >> value)) throw std::runtime_error("invalid list element");
            elem_list* node = new elem_list;
            node->data = value;
            node->next = nullptr;
            *tail = node;
            tail = &node->next;
        }
    } catch (...) {
        delete_list(begin);
        throw;
    }
    return begin;
}

void delete_list(elem_list*& begin) {
    while (begin != nullptr) {
        elem_list* next = begin->next;
        delete begin;
        begin = next;
    }
}

void print(const elem_list* begin) {
    for (const elem_list* current = begin; current != nullptr; current = current->next) {
        if (current != begin) std::cout << ' ';
        std::cout << current->data;
    }
    std::cout << '\n';
}

int length(const elem_list* begin) {
    int result = 0;
    for (const elem_list* current = begin; current != nullptr; current = current->next)
        ++result;
    return result;
}

elem_list* find(const elem_list* begin, datatype x) {
    for (const elem_list* current = begin; current != nullptr; current = current->next)
        if (current->data == x) return const_cast<elem_list*>(current);
    return nullptr;
}

datatype first(const elem_list* begin) {
    if (begin == nullptr) throw std::runtime_error("list is empty");
    return begin->data;
}

elem_list* add_first(elem_list*& begin, datatype x) {
    elem_list* node = new elem_list;
    node->data = x;
    node->next = begin;
    begin = node;
    return node;
}

elem_list* add_last(elem_list*& begin, datatype x) {
    elem_list* node = new elem_list;
    node->data = x;
    node->next = nullptr;
    if (begin == nullptr) {
        begin = node;
        return node;
    }
    elem_list* current = begin;
    while (current->next != nullptr) current = current->next;
    current->next = node;
    return node;
}

elem_list* insert_before(elem_list*& begin, elem_list* item, datatype x) {
    if (item == nullptr) throw std::invalid_argument("insertion item is null");
    elem_list** link = &begin;
    while (*link != item) {
        if (*link == nullptr) throw std::runtime_error("insertion item is not in list");
        link = &(*link)->next;
    }
    elem_list* node = new elem_list;
    node->data = x;
    node->next = item;
    *link = node;
    return node;
}

void remove_after(elem_list* item) {
    if (item == nullptr || item->next == nullptr) return;
    elem_list* removed = item->next;
    item->next = removed->next;
    delete removed;
}

elem_list* insert_after_value(elem_list*& begin, datatype value, datatype x) {
    elem_list* item = find(begin, value);
    if (item == nullptr) throw std::runtime_error("value is not in list");
    elem_list* node = new elem_list;
    node->data = x;
    node->next = item->next;
    item->next = node;
    return node;
}

int remove_all(elem_list*& begin, datatype x) {
    int removedCount = 0;
    elem_list** link = &begin;
    while (*link != nullptr) {
        if ((*link)->data == x) {
            elem_list* removed = *link;
            *link = removed->next;
            delete removed;
            ++removedCount;
        } else {
            link = &(*link)->next;
        }
    }
    return removedCount;
}

bool is_non_decreasing(const elem_list* begin) {
    if (begin == nullptr) return true;
    for (const elem_list* current = begin; current->next != nullptr; current = current->next)
        if (current->data > current->next->data) return false;
    return true;
}

bool all_of(const elem_list* begin, bool (*condition)(datatype)) {
    if (condition == nullptr) throw std::invalid_argument("condition is null");
    for (const elem_list* current = begin; current != nullptr; current = current->next)
        if (!condition(current->data)) return false;
    return true;
}

void reverse_list(elem_list*& begin) {
    elem_list* previous = nullptr;
    elem_list* current = begin;
    while (current != nullptr) {
        elem_list* next = current->next;
        current->next = previous;
        previous = current;
        current = next;
    }
    begin = previous;
}
