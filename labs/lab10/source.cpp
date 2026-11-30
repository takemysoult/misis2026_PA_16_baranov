#include "header.h"

namespace {
    void checkString(const char* str) {
        if (str == nullptr) throw ERROR_NULL_STRING;
    }

    int length(const char* str) {
        int result = 0;
        while (str[result] != '\0') ++result;
        return result;
    }
}

int str_cmp(const char* str1, const char* str2) {
    checkString(str1);
    checkString(str2);
    while (*str1 != '\0' && *str1 == *str2) {
        ++str1;
        ++str2;
    }
    return static_cast<unsigned char>(*str1) - static_cast<unsigned char>(*str2);
}

int word_count(const char* str) {
    checkString(str);
    int count = 0;
    bool inWord = false;
    for (const char* p = str; *p != '\0'; ++p) {
        if (*p != ' ' && !inWord) {
            ++count;
            inWord = true;
        } else if (*p == ' ') {
            inWord = false;
        }
    }
    return count;
}

const char* str_chr(const char* str, char c) {
    checkString(str);
    const char* p = str;
    while (*p != '\0' && *p != c) ++p;
    return *p == c ? p : nullptr;
}

void trim_chr(char* str, char c) {
    checkString(str);
    const char* position = str_chr(str, c);
    if (position == nullptr) throw ERROR_CHAR_NOT_FOUND;
    if (*position != '\0') {
        char* end = str + (position - str);
        *(end + 1) = '\0';
    }
}

void insert_str(char* str, char c) {
    checkString(str);
    int len = length(str);
    if (len + 1 >= MAX_LENGTH) throw ERROR_STRING_TOO_LONG;
    if (c == '\0') return;
    str[len] = c;
    str[len + 1] = '\0';
}

void remove_space(char*& str) {
    checkString(str);
    int newLength = 0;
    for (const char* p = str; *p != '\0'; ++p) {
        if (*p != ' ') ++newLength;
    }
    char* result = new char[newLength + 1];
    char* destination = result;
    for (const char* p = str; *p != '\0'; ++p) {
        if (*p != ' ') {
            *destination = *p;
            ++destination;
        }
    }
    *destination = '\0';
    delete[] str;
    str = result;
}

void insert_str(char*& str, const char* substr, char c) {
    if (str == nullptr || substr == nullptr)
        throw (char*)"insert is impossible: null string";
    int oldLength = length(str);
    int insertedLength = length(substr);
    int position = 0;
    while (position < oldLength && str[position] != c) ++position;
    if (position == oldLength) throw (char*)"insert is impossible: character not found";

    char* result = new char[oldLength + insertedLength + 1];
    int resultIndex = 0;
    for (int i = 0; i <= position; ++i) result[resultIndex++] = str[i];
    for (int i = 0; i < insertedLength; ++i) result[resultIndex++] = substr[i];
    for (int i = position + 1; i < oldLength; ++i) result[resultIndex++] = str[i];
    result[resultIndex] = '\0';
    delete[] str;
    str = result;
}
