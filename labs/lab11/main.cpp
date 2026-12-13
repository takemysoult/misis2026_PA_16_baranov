#include <iostream>
#include <string>
#include "header.h"

using namespace std;

int main() {
    cout << "LAB 11. STD::STRING\n";

    cout << "\n1. Word count\n";
    cout << "\"  one  two three \": " << wordCount("  one  two three ") << '\n';
    cout << "spaces only: " << wordCount("   ") << '\n';

    cout << "\n2. Remove character\n";
    string str = "abracadabra";
    removeChar(str, 'a');
    cout << str << '\n';

    cout << "\n3. Insert after first character\n";
    str = "one,two,three";
    insertAfterFirst(str, " INSERTED", ',');
    cout << str << '\n';
    cout << "missing character: " << boolalpha << insertAfterFirst(str, "x", ';') << '\n';

    cout << "\n4. Remove first longest word\n";
    str = "  short longest other  ";
    removeLongestWord(str);
    cout << '"' << str << "\"\n";
    str = "same size";
    removeLongestWord(str);
    cout << '"' << str << "\"\n";

    cout << "\n5. Replace even words\n";
    str = "one two three four five";
    replaceEvenWords(str, "X");
    cout << str << '\n';

    cout << "\n6. Reverse odd words\n";
    str = "one two three four five";
    reverseOddWords(str);
    cout << str << '\n';

    cout << "\n7. Normalize spaces\n";
    str = "  Hello ,world !  How   are you?Fine...  ";
    normalizeSpaces(str);
    cout << '"' << str << "\"\n";

    return 0;
}
