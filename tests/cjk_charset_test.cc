// Traditional Chinese translations stay in Big5, as the original game does.
// The shared CJK decoder must preserve Big5 and GBK pairs and round-trip text
// through the mobile UI.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <string>

#include "cjk_charset.h"

using namespace fallout;

#define CHECK(condition)                                                       \
    do {                                                                       \
        if (!(condition)) {                                                    \
            fprintf(stderr, "FAIL: line %d: %s\n", __LINE__, #condition);     \
            exit(EXIT_FAILURE);                                                \
        }                                                                      \
    } while (false)

namespace {

std::string bytes(std::initializer_list<unsigned char> values)
{
    std::string result;
    for (unsigned char value : values) {
        result.push_back(static_cast<char>(value));
    }
    return result;
}

} // namespace

int main()
{
    CHECK(cjkEncodingFromName("Big5") == CjkEncoding::Big5);
    CHECK(cjkEncodingFromName("CP950") == CjkEncoding::Big5);
    CHECK(cjkEncodingFromName("GBK") == CjkEncoding::Gbk);

    // "力量" in Big5.
    const std::string traditional = bytes({ 0xA4, 0x4F, 0xB6, 0x71 });
    CHECK(cjkDecodeString(traditional.c_str(), CjkEncoding::Big5) == U"力量");

    int length = 0;
    CHECK(cjkDecodeChar(traditional.c_str(), CjkEncoding::Big5, &length) == U'力');
    CHECK(length == 2);

    // Existing Simplified Chinese support must remain GBK.
    const std::string simplified = bytes({ 0xC1, 0xA6, 0xC1, 0xBF });
    CHECK(cjkDecodeString(simplified.c_str(), CjkEncoding::Gbk) == U"力量");

    CHECK(cjkEncodeString(U"力量", CjkEncoding::Big5) == traditional);
    CHECK(cjkEncodeString(U"力量", CjkEncoding::Gbk) == simplified);

    // A broken trailing lead byte must not read past the end of the string.
    const std::string broken = bytes({ 0xA4 });
    CHECK(cjkDecodeString(broken.c_str(), CjkEncoding::Big5) == U"\uFFFD");

    printf("cjk_charset_test: ok\n");
    return 0;
}
