// Every non-ASCII character used by the bundled Traditional/Simplified
// Chinese mobile UI must have a glyph in the matching Noto font.

#include <stdio.h>
#include <stdlib.h>

#include <fstream>
#include <iterator>
#include <set>
#include <string>
#include <vector>

#define STB_TRUETYPE_IMPLEMENTATION
#include <stb_truetype.h>

#include "cjk_charset.h"

using namespace fallout;

static bool check(const char* fontPath, const char* messagePath, CjkEncoding encoding)
{
    std::ifstream fontFile(fontPath, std::ios::binary);
    std::vector<unsigned char> font((std::istreambuf_iterator<char>(fontFile)), {});
    std::ifstream messageFile(messagePath, std::ios::binary);
    std::string message((std::istreambuf_iterator<char>(messageFile)), {});
    if (font.empty() || message.empty()) {
        fprintf(stderr, "can't read %s or %s\n", fontPath, messagePath);
        return false;
    }

    stbtt_fontinfo info;
    if (!stbtt_InitFont(&info, font.data(), stbtt_GetFontOffsetForIndex(font.data(), 0))) {
        fprintf(stderr, "can't read font %s\n", fontPath);
        return false;
    }

    std::set<char32_t> missing;
    const char* cursor = message.c_str();
    while (*cursor != '\0') {
        int length = 0;
        char32_t codepoint = cjkDecodeChar(cursor, encoding, &length);
        if (length <= 0) {
            break;
        }
        // A malformed comment byte decodes to the replacement character;
        // comments aren't drawn, and fonts aren't required to contain it.
        if (codepoint >= 0x80 && codepoint != 0xFFFD
            && stbtt_FindGlyphIndex(&info, static_cast<int>(codepoint)) == 0) {
            missing.insert(codepoint);
        }
        cursor += length;
    }

    if (!missing.empty()) {
        fprintf(stderr, "%s: %zu characters missing:\n", fontPath, missing.size());
        for (char32_t codepoint : missing) {
            fprintf(stderr, "  U+%04X\n", static_cast<unsigned>(codepoint));
        }
        return false;
    }
    return true;
}

int main(int argc, char** argv)
{
    if (argc != 5) {
        fprintf(stderr, "usage: %s TC.ttf TC.msg SC.ttf SC.msg\n", argv[0]);
        return 2;
    }
    bool ok = check(argv[1], argv[2], CjkEncoding::Big5)
        && check(argv[3], argv[4], CjkEncoding::Gbk);
    if (ok) {
        printf("cjk_font_coverage_test: ok\n");
    }
    return ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
