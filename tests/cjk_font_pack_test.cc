// A broken external Chinese font.ini must not prevent the bundled CJK font
// from being tried. This is the fallback used by the mobile APK.
//
// An external face that opens but cannot draw Han is also unusable: it must
// not be selected ahead of the bundled Noto font, or game text is drawn as "?".

#include <stdio.h>
#include <stdlib.h>

#include <fstream>
#include <iterator>
#include <vector>

#include "cjk_font_pack.h"

#define CHECK(condition)                                                  \
    do {                                                                  \
        if (!(condition)) {                                               \
            fprintf(stderr, "FAIL: line %d: %s\n", __LINE__, #condition); \
            exit(EXIT_FAILURE);                                           \
        }                                                                 \
    } while (false)

int main(int argc, char** argv)
{
    const fallout::CjkFontPack packs[] = {
        { "fonts/chs/font.ini", "fonts/chs/", false },
        { "fonts/font.ini", "fonts/", false },
        { "fonts/cjk/font.ini", "fonts/cjk/", true },
    };

    int attempts = 0;
    int selected = fallout::cjkFontPackLoadFirst(packs, sizeof(packs) / sizeof(packs[0]), [&](const fallout::CjkFontPack& pack) {
        attempts++;
        return pack.builtIn;
    });

    CHECK(selected == 2);
    CHECK(attempts == 3);
    CHECK(packs[selected].builtIn);

    CHECK(argc == 3);
    std::ifstream monoFile(argv[1], std::ios::binary);
    std::vector<unsigned char> mono((std::istreambuf_iterator<char>(monoFile)), {});
    std::ifstream notoFile(argv[2], std::ios::binary);
    std::vector<unsigned char> noto((std::istreambuf_iterator<char>(notoFile)), {});
    CHECK(!mono.empty());
    CHECK(!noto.empty());
    CHECK(!fallout::cjkFontDataCoversHan(mono.data(), static_cast<int>(mono.size())));
    CHECK(fallout::cjkFontDataCoversHan(noto.data(), static_cast<int>(noto.size())));

    const fallout::CjkFontPack hanPacks[] = {
        { "fonts/font.ini", "fonts/", false },
        { "fonts/cjk/font.ini", "fonts/cjk/", true },
    };
    int hanSelected = fallout::cjkFontPackLoadFirst(hanPacks, 2, [&](const fallout::CjkFontPack& pack) {
        const std::vector<unsigned char>& face = pack.builtIn ? noto : mono;
        return fallout::cjkFontDataCoversHan(face.data(), static_cast<int>(face.size()));
    });
    CHECK(hanSelected == 1);
    CHECK(hanPacks[hanSelected].builtIn);

    fprintf(stderr, "cjk_font_pack_test: ok\n");
    return 0;
}
