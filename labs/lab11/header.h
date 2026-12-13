#ifndef LAB11_HEADER_H
#define LAB11_HEADER_H

#include <string>

int wordCount(const std::string& str);
void removeChar(std::string& str, char c);
bool insertAfterFirst(std::string& str, const std::string& insertion, char c);
void removeLongestWord(std::string& str);
void replaceEvenWords(std::string& str, const std::string& replacement);
void reverseOddWords(std::string& str);
void normalizeSpaces(std::string& str);

#endif
