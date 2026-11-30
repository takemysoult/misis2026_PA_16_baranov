#include "CppUnitTest.h"
#include "../header.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab10Tests
{
    char* makeString(const char* source)
    {
        int len = 0;
        while (source[len] != '\0') ++len;
        char* result = new char[len + 1];
        for (int i = 0; i <= len; ++i) result[i] = source[i];
        return result;
    }

    void assertStringsEqual(const char* expected, const char* actual)
    {
        int i = 0;
        for (; expected[i] != '\0' && actual[i] != '\0'; ++i)
            Assert::AreEqual(expected[i], actual[i]);
        Assert::AreEqual(expected[i], actual[i]);
    }

    TEST_CLASS(StringTests)
    {
    public:
        TEST_METHOD(Compare)
        {
            Assert::AreEqual(0, str_cmp("abc", "abc"));
            Assert::IsTrue(str_cmp("abd", "abc") > 0);
            Assert::IsTrue(str_cmp("abc", "abd") < 0);
            Assert::IsTrue(str_cmp("ab", "abc") < 0);
            Assert::IsTrue(str_cmp("abc", "ab") > 0);
            Assert::AreEqual(0, str_cmp("", ""));
        }

        TEST_METHOD(WordCount)
        {
            Assert::AreEqual(3, word_count("  one  two three "));
            Assert::AreEqual(1, word_count("word"));
            Assert::AreEqual(0, word_count(""));
            Assert::AreEqual(0, word_count("   "));
        }

        TEST_METHOD(FindCharacter)
        {
            const char str[] = "abracadabra";
            Assert::IsTrue(str_chr(str, 'b') == str + 1);
            Assert::IsTrue(str_chr(str, 'c') == str + 4);
            Assert::IsTrue(str_chr(str, 'x') == nullptr);
        }

        TEST_METHOD(Trim)
        {
            char str[MAX_LENGTH] = "first,second";
            trim_chr(str, ',');
            assertStringsEqual("first,", str);
        }

        TEST_METHOD(TrimMissingCharacterThrows)
        {
            char str[MAX_LENGTH] = "abc";
            Assert::ExpectException<int>([&str]() { trim_chr(str, 'x'); });
            assertStringsEqual("abc", str);
        }

        TEST_METHOD(Append)
        {
            char str[MAX_LENGTH] = "abc";
            insert_str(str, '!');
            assertStringsEqual("abc!", str);
        }

        TEST_METHOD(AppendToEmpty)
        {
            char str[MAX_LENGTH] = "";
            insert_str(str, 'x');
            assertStringsEqual("x", str);
        }

        TEST_METHOD(AppendToFullStringThrows)
        {
            char str[MAX_LENGTH];
            for (int i = 0; i < MAX_LENGTH - 1; ++i) str[i] = 'a';
            str[MAX_LENGTH - 1] = '\0';
            Assert::ExpectException<int>([&str]() { insert_str(str, 'x'); });
        }

        TEST_METHOD(RemoveSpaces)
        {
            char* str = makeString("  a b  c   de ");
            remove_space(str);
            assertStringsEqual("abcde", str);
            delete[] str;
        }

        TEST_METHOD(RemoveSpacesFromEmpty)
        {
            char* str = makeString("");
            remove_space(str);
            assertStringsEqual("", str);
            delete[] str;
        }

        TEST_METHOD(InsertSubstring)
        {
            char* str = makeString("one,two,three");
            insert_str(str, " INSERTED", ',');
            assertStringsEqual("one, INSERTEDtwo,three", str);
            delete[] str;
        }

        TEST_METHOD(InsertEmptySubstring)
        {
            char* str = makeString("abc");
            insert_str(str, "", 'b');
            assertStringsEqual("abc", str);
            delete[] str;
        }

        TEST_METHOD(InsertMissingCharacterThrows)
        {
            char* str = makeString("abc");
            Assert::ExpectException<char*>([&str]() { insert_str(str, "x", 'z'); });
            assertStringsEqual("abc", str);
            delete[] str;
        }

        TEST_METHOD(NullStringThrows)
        {
            Assert::ExpectException<int>([]() { word_count(nullptr); });
            Assert::ExpectException<char*>([]() {
                char* str = nullptr;
                insert_str(str, "x", 'a');
            });
        }
    };
}
