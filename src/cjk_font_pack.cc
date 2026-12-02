#include "cjk_font_pack.h"

// This TU only asks whether a face contains Han. The rest of stb is unused;
// keep it static so it is not exported next to the other font managers.
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#endif
#define STB_TRUETYPE_IMPLEMENTATION
#define STBTT_STATIC
#include <stb_truetype.h>
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

namespace fallout {

int cjkFontPackLoadFirst(const CjkFontPack* packs, size_t count, const CjkFontPackLoader& loader)
{
    if (packs == nullptr || !loader) {
        return -1;
    }

    for (size_t index = 0; index < count; index++) {
        if (loader(packs[index])) {
            return static_cast<int>(index);
        }
    }
    return -1;
}

bool cjkFontDataCoversHan(const unsigned char* fontData, int size)
{
    if (fontData == nullptr || size <= 0) {
        return false;
    }
    int offset = stbtt_GetFontOffsetForIndex(fontData, 0);
    if (offset < 0) {
        return false;
    }
    stbtt_fontinfo font;
    if (!stbtt_InitFont(&font, fontData, offset)) {
        return false;
    }
    // U+4E00 (一) is present in both Noto Sans SC and TC and absent from the
    // Latin faces shipped for the English UI.
    return stbtt_FindGlyphIndex(&font, 0x4E00) != 0;
}

} // namespace fallout
