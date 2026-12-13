#include "CppUnitTest.h"
#include "../header.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab11Tests
{
    TEST_CLASS(StringTests)
    {
    public:
        TEST_METHOD(WordCount)
        {
            Assert::AreEqual(3, wordCount("  one  two three "));
            Assert::AreEqual(1, wordCount("word"));
            Assert::AreEqual(0, wordCount(""));
            Assert::AreEqual(0, wordCount("   "));
        }

        TEST_METHOD(RemoveCharacter)
        {
            std::string str = "abracadabra";
            removeChar(str, 'a');
            Assert::AreEqual("brcdbr", str.c_str());
            removeChar(str, 'x');
            Assert::AreEqual("brcdbr", str.c_str());
        }

        TEST_METHOD(RemoveAllCharacters)
        {
            std::string str = "aaaa";
            removeChar(str, 'a');
            Assert::IsTrue(str.empty());
        }

        TEST_METHOD(InsertAfterFirst)
        {
            std::string str = "one,two,three";
            Assert::IsTrue(insertAfterFirst(str, " INSERTED", ','));
            Assert::AreEqual("one, INSERTEDtwo,three", str.c_str());
        }

        TEST_METHOD(InsertEmptyAndMissing)
        {
            std::string str = "abc";
            Assert::IsTrue(insertAfterFirst(str, "", 'b'));
            Assert::AreEqual("abc", str.c_str());
            Assert::IsFalse(insertAfterFirst(str, "x", 'z'));
            Assert::AreEqual("abc", str.c_str());
        }

        TEST_METHOD(RemoveLongestWord)
        {
            std::string str = "  short longest other  ";
            removeLongestWord(str);
            Assert::AreEqual("  short other  ", str.c_str());
        }

        TEST_METHOD(RemoveFirstOfEqualLength)
        {
            std::string str = "same size";
            removeLongestWord(str);
            Assert::AreEqual("size", str.c_str());
        }

        TEST_METHOD(RemoveLastAndOnlyWords)
        {
            std::string str = "a longest";
            removeLongestWord(str);
            Assert::AreEqual("a", str.c_str());
            str = "  single  ";
            removeLongestWord(str);
            Assert::IsTrue(str.empty());
            removeLongestWord(str);
            Assert::IsTrue(str.empty());
        }

        TEST_METHOD(ReplaceEvenWords)
        {
            std::string str = " one  two three four ";
            replaceEvenWords(str, "X");
            Assert::AreEqual(" one  X three X ", str.c_str());
        }

        TEST_METHOD(ReplaceWithEmptyWord)
        {
            std::string str = "one two three";
            replaceEvenWords(str, "");
            Assert::AreEqual("one  three", str.c_str());
        }

        TEST_METHOD(ReverseOddWords)
        {
            std::string str = " one  two three four five ";
            reverseOddWords(str);
            Assert::AreEqual(" eno  two eerht four evif ", str.c_str());
        }

        TEST_METHOD(ReverseOneLetterWords)
        {
            std::string str = "a bb c";
            reverseOddWords(str);
            Assert::AreEqual("a bb c", str.c_str());
        }

        TEST_METHOD(NormalizeSpaces)
        {
            std::string str = "  Hello ,world !  How   are you?Fine...  ";
            normalizeSpaces(str);
            Assert::AreEqual("Hello, world! How are you? Fine...", str.c_str());
        }

        TEST_METHOD(NormalizeEmptyAndPunctuation)
        {
            std::string str = "   ";
            normalizeSpaces(str);
            Assert::IsTrue(str.empty());
            str = " , ; ! ";
            normalizeSpaces(str);
            Assert::AreEqual(",;!", str.c_str());
        }
    };
}
