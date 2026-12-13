#ifndef LAB12_HEADER_H
#define LAB12_HEADER_H

struct elem_list {
    typedef int datatype;
    datatype data;
    elem_list* next;
};

typedef elem_list::datatype datatype;

elem_list* read_list(int length);
void delete_list(elem_list*& begin);
void print(const elem_list* begin);
int length(const elem_list* begin);
elem_list* find(const elem_list* begin, datatype x);
datatype first(const elem_list* begin);
elem_list* add_first(elem_list*& begin, datatype x);
elem_list* add_last(elem_list*& begin, datatype x);
elem_list* insert_before(elem_list*& begin, elem_list* item, datatype x);
void remove_after(elem_list* item);
elem_list* insert_after_value(elem_list*& begin, datatype value, datatype x);
int remove_all(elem_list*& begin, datatype x);
bool is_non_decreasing(const elem_list* begin);
bool all_of(const elem_list* begin, bool (*condition)(datatype));
void reverse_list(elem_list*& begin);

#endif
