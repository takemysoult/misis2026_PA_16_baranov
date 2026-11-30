#ifndef LAB10_HEADER_H
#define LAB10_HEADER_H

const int MAX_LENGTH = 256;
const int ERROR_NULL_STRING = 1;
const int ERROR_CHAR_NOT_FOUND = 2;
const int ERROR_STRING_TOO_LONG = 3;

int str_cmp(const char* str1, const char* str2);
int word_count(const char* str);
const char* str_chr(const char* str, char c);
void trim_chr(char* str, char c);
void insert_str(char* str, char c);

// str должен быть выделен через new[]
void remove_space(char*& str);
// при невозможной вставке выбрасывается char*
void insert_str(char*& str, const char* substr, char c);

#endif
