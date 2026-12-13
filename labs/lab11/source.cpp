#include "header.h"

namespace {
    bool isPunctuation(char c) {
        return std::string(".,!?;:").find(c) != std::string::npos;
    }
}

int wordCount(const std::string& str) {
    int count = 0;
    std::string::size_type position = str.find_first_not_of(' ');
    while (position != std::string::npos) {
        ++count;
        position = str.find(' ', position);
        position = str.find_first_not_of(' ', position);
    }
    return count;
}

void removeChar(std::string& str, char c) {
    std::string::size_type position = str.find(c);
    while (position != std::string::npos) {
        str.erase(position, 1);
        position = str.find(c, position);
    }
}

bool insertAfterFirst(std::string& str, const std::string& insertion, char c) {
    std::string::size_type position = str.find(c);
    if (position == std::string::npos) return false;
    str.insert(position + 1, insertion);
    return true;
}

void removeLongestWord(std::string& str) {
    std::string::size_type longestStart = 0;
    std::string::size_type longestLength = 0;
    std::string::size_type position = str.find_first_not_of(' ');

    while (position != std::string::npos) {
        std::string::size_type end = str.find(' ', position);
        if (end == std::string::npos) end = str.length();
        if (end - position > longestLength) {
            longestStart = position;
            longestLength = end - position;
        }
        position = str.find_first_not_of(' ', end);
    }

    if (longestLength == 0) return;
    std::string::size_type afterSpaces = str.find_first_not_of(' ', longestStart + longestLength);
    if (afterSpaces != std::string::npos) {
        str.erase(longestStart, afterSpaces - longestStart);
    } else if (longestStart > 0) {
        std::string::size_type previousEnd = str.find_last_not_of(' ', longestStart - 1);
        str.erase(previousEnd + 1);
    } else {
        str.clear();
    }
}

void replaceEvenWords(std::string& str, const std::string& replacement) {
    int number = 0;
    std::string::size_type position = str.find_first_not_of(' ');
    while (position != std::string::npos) {
        ++number;
        std::string::size_type end = str.find(' ', position);
        if (end == std::string::npos) end = str.length();
        if (number % 2 == 0) {
            str.replace(position, end - position, replacement);
            position += replacement.length();
        } else {
            position = end;
        }
        position = str.find_first_not_of(' ', position);
    }
}

void reverseOddWords(std::string& str) {
    int number = 0;
    std::string::size_type position = str.find_first_not_of(' ');
    while (position != std::string::npos) {
        ++number;
        std::string::size_type end = str.find(' ', position);
        if (end == std::string::npos) end = str.length();
        if (number % 2 == 1) {
            for (std::string::size_type left = position, right = end - 1;
                 left < right; ++left, --right) {
                char temporary = str[left];
                str[left] = str[right];
                str[right] = temporary;
            }
        }
        position = str.find_first_not_of(' ', end);
    }
}

void normalizeSpaces(std::string& str) {
    std::string result;
    bool spacePending = false;
    for (std::string::size_type i = 0; i < str.length(); ++i) {
        if (str[i] == ' ') {
            spacePending = !result.empty();
        } else if (isPunctuation(str[i])) {
            result.push_back(str[i]);
            spacePending = true;
        } else {
            if (spacePending && !result.empty()) result.push_back(' ');
            result.push_back(str[i]);
            spacePending = false;
        }
    }
    str = result;
}
