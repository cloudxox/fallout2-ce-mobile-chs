// Chinese dialogue has no spaces. A line wider than the box must break on
// characters. English still breaks on spaces, and a word that fits is not
// split.

#include <stdio.h>
#include <stdlib.h>

#include <string>

#include "mui_text_wrap.h"

#define CHECK(condition)                                                  \
    do {                                                                  \
        if (!(condition)) {                                               \
            fprintf(stderr, "FAIL: line %d: %s\n", __LINE__, #condition); \
            exit(EXIT_FAILURE);                                           \
        }                                                                 \
    } while (false)

namespace {

float unitWidth(const std::u32string& text)
{
    return static_cast<float>(text.size());
}

} // namespace

int main()
{
    const std::u32string chinese = U"中文没有空格";
    const auto chineseLines = fallout::muiWrapTextToWidth(chinese, 2.0f, unitWidth);
    CHECK(chineseLines.size() == 3);
    CHECK(chineseLines[0] == U"中文");
    CHECK(chineseLines[1] == U"没有");
    CHECK(chineseLines[2] == U"空格");
    for (const std::u32string& line : chineseLines) {
        CHECK(line.size() <= 2);
    }

    const auto english = fallout::muiWrapTextToWidth(U"hello world", 5.0f, unitWidth);
    CHECK(english.size() == 2);
    CHECK(english[0] == U"hello");
    CHECK(english[1] == U"world");

    const auto sentence = fallout::muiWrapTextToWidth(U"one two", 7.0f, unitWidth);
    CHECK(sentence.size() == 1);
    CHECK(sentence[0] == U"one two");

    const auto longWord = fallout::muiWrapTextToWidth(U"abcdef", 3.0f, unitWidth);
    CHECK(longWord.size() == 2);
    CHECK(longWord[0] == U"abc");
    CHECK(longWord[1] == U"def");

    const auto broken = fallout::muiWrapTextToWidth(U"ab\ncd", 10.0f, unitWidth);
    CHECK(broken.size() == 2);
    CHECK(broken[0] == U"ab");
    CHECK(broken[1] == U"cd");

    fprintf(stderr, "mui_text_wrap_test: ok\n");
    return 0;
}
