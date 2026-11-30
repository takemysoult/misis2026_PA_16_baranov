#include <iostream>
#include "header.h"

using namespace std;

char* makeString(const char* source) {
    int len = 0;
    while (source[len] != '\0') ++len;
    char* result = new char[len + 1];
    for (int i = 0; i <= len; ++i) result[i] = source[i];
    return result;
}

int main() {
    cout << "LAB 10. NULL-TERMINATED STRINGS\n";

    cout << "\n1. Compare strings\n";
    cout << "abc / abc: " << str_cmp("abc", "abc") << '\n';
    cout << "abd / abc: " << str_cmp("abd", "abc") << '\n';
    cout << "ab / abc: " << str_cmp("ab", "abc") << '\n';

    cout << "\n2. Word count\n";
    cout << "\"  one  two three \": " << word_count("  one  two three ") << '\n';
    cout << "empty string: " << word_count("") << '\n';
    cout << "spaces only: " << word_count("   ") << '\n';

    cout << "\n3. Find first character\n";
    const char text[] = "abracadabra";
    const char* found = str_chr(text, 'c');
    cout << "c position: " << (found == nullptr ? -1 : found - text) << '\n';
    found = str_chr(text, 'x');
    cout << "x found: " << boolalpha << (found != nullptr) << '\n';

    cout << "\n4. Trim after character\n";
    char trimmed[MAX_LENGTH] = "first,second";
    trim_chr(trimmed, ',');
    cout << trimmed << '\n';
    try {
        trim_chr(trimmed, 'x');
    } catch (int error) {
        if (error == ERROR_CHAR_NOT_FOUND) cout << "error: character not found\n";
    }

    cout << "\n5. Append character\n";
    char appended[MAX_LENGTH] = "abc";
    insert_str(appended, '!');
    cout << appended << '\n';

    cout << "\n6. Remove all spaces from dynamic string\n";
    char* dynamic = makeString("  a b  c   de ");
    remove_space(dynamic);
    cout << dynamic << '\n';
    delete[] dynamic;

    cout << "\n7. Insert substring after first character\n";
    dynamic = makeString("one,two,three");
    insert_str(dynamic, " INSERTED", ',');
    cout << dynamic << '\n';
    delete[] dynamic;

    dynamic = makeString("abc");
    try {
        insert_str(dynamic, "x", 'z');
    } catch (char* error) {
        cout << error << '\n';
    }
    delete[] dynamic;

    return 0;
}
