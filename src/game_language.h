#ifndef FALLOUT_GAME_LANGUAGE_H_
#define FALLOUT_GAME_LANGUAGE_H_

namespace fallout {

// Chinese translation packs use several names for the same script. These
// helpers keep the engine and the app's native screens on "chs"/"cht".
bool gameLanguageIsChinese(const char* language);
bool gameLanguageIsTraditionalChinese(const char* language);

// The canonical language to use with TEXT, choosing a Chinese script from
// the TEXT folders when the config's name has no matching alias.
const char* gameLanguage(const char* configured,
    bool hasConfiguredText,
    const char* simplifiedText,
    const char* traditionalText);

// Bundled engine UI messages (`text/<folder>/game/ce.msg`). Simplified
// aliases use `chinese`; Traditional aliases use `cht`.
const char* gameLanguageUiFolder(const char* language);

// First TEXT folder that contains the caller's file. The configured name is
// tried before its aliases. Returns nullptr when none of those folders have
// the file; English is the caller's decision, not this function's.
typedef bool (*GameLanguageFolderExists)(const char* folder, void* context);
const char* gameLanguageFindTextFolder(const char* language, GameLanguageFolderExists exists, void* context);

} // namespace fallout

#endif /* FALLOUT_GAME_LANGUAGE_H_ */
