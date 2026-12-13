#if defined(_MSC_VER) && defined(_DEBUG)
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#endif
#include <iostream>
#include <stdexcept>
#include "header.h"

using namespace std;

bool isPositive(datatype value) {
    return value > 0;
}

int main() {
#if defined(_MSC_VER) && defined(_DEBUG)
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif
    cout << "LAB 12. SINGLY LINKED LIST\n";
    elem_list* list = nullptr;
    try {
        cout << "\n1-2. Enter list length and its elements: ";
        int count;
        if (!(cin >> count)) throw runtime_error("invalid list length");
        list = read_list(count);

        cout << "\n4-5. List and its length\n";
        print(list);
        cout << length(list) << '\n';

        cout << "\n6. Find first value 2\n";
        elem_list* found = find(list, 2);
        cout << (found == nullptr ? "not found" : "found") << '\n';

        cout << "\n7. First value / empty list\n";
        if (list != nullptr) cout << first(list) << '\n';
        try {
            first(nullptr);
        } catch (const exception& error) {
            cout << error.what() << '\n';
        }

        cout << "\n8-9. Add first and last\n";
        add_first(list, -1);
        add_last(list, 10);
        print(list);

        cout << "\n10. Insert before first value 2\n";
        found = find(list, 2);
        if (found != nullptr) insert_before(list, found, 1);
        print(list);

        cout << "\n11. Remove after head / after null\n";
        remove_after(list);
        remove_after(nullptr);
        print(list);

        cout << "\n12. Insert after first value 2\n";
        if (find(list, 2) != nullptr) insert_after_value(list, 2, 3);
        print(list);
        try {
            insert_after_value(list, 100, 0);
        } catch (const exception& error) {
            cout << error.what() << '\n';
        }

        cout << "\n13. Remove all values 3\n";
        add_last(list, 3);
        cout << "removed: " << remove_all(list, 3) << '\n';
        print(list);

        cout << "\n14-15. Order and condition\n";
        cout << boolalpha << "non-decreasing: " << is_non_decreasing(list) << '\n';
        cout << "all positive: " << all_of(list, isPositive) << '\n';
        cout << "empty list satisfies condition: " << all_of(nullptr, isPositive) << '\n';

        cout << "\n16. Reverse\n";
        reverse_list(list);
        print(list);

        cout << "\n3. Delete list\n";
        delete_list(list);
        cout << "pointer is null: " << (list == nullptr) << '\n';
    } catch (const exception& error) {
        cerr << "error: " << error.what() << '\n';
        delete_list(list);
        return 1;
    }
    delete_list(list);
    return 0;
}
