// Chinese packs disagree about [system] language and their TEXT folder name:
// chinese/CHS and cht/CHT both occur. The engine keeps the configured
// language when possible and maps the pair only when the named folder is not
// the one in the game data.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game_language.h"

#define CHECK(condition)                                                  \
    do {                                                                  \
        if (!(condition)) {                                               \
            fprintf(stderr, "FAIL: line %d: %s\n", __LINE__, #condition); \
            exit(EXIT_FAILURE);                                           \
        }                                                                 \
    } while (false)

namespace {

bool onlyBundledChineseFolders(const char* folder, void*)
{
    return strcmp(folder, "chinese") == 0 || strcmp(folder, "cht") == 0;
}

bool chsFolderPresent(const char* folder, void*)
{
    return strcmp(folder, "chs") == 0;
}

bool noTextFolder(const char*, void*)
{
    return false;
}

bool englishFolderPresent(const char* folder, void*)
{
    return strcmp(folder, "english") == 0;
}

} // namespace

int main()
{
    CHECK(!fallout::gameLanguageIsChinese("english"));
    CHECK(!fallout::gameLanguageIsTraditionalChinese("chs"));
    CHECK(fallout::gameLanguageIsChinese("chinese"));
    CHECK(fallout::gameLanguageIsChinese("zh-CN"));
    CHECK(fallout::gameLanguageIsTraditionalChinese("traditional-chinese"));
    CHECK(fallout::gameLanguageIsTraditionalChinese("zh-Hant"));

    CHECK(strcmp(fallout::gameLanguage("chinese", true, "chinese", nullptr), "chinese") == 0);
    CHECK(strcmp(fallout::gameLanguage("chs", true, "chs", nullptr), "chs") == 0);
    CHECK(strcmp(fallout::gameLanguage("chs", false, "chinese", nullptr), "chinese") == 0);
    CHECK(strcmp(fallout::gameLanguage("traditional-chinese", true, nullptr, "traditional-chinese"), "traditional-chinese") == 0);
    CHECK(strcmp(fallout::gameLanguage("cht", true, nullptr, "cht"), "cht") == 0);
    CHECK(strcmp(fallout::gameLanguage("cht", false, "chs", nullptr), "chs") == 0);
    CHECK(strcmp(fallout::gameLanguage("english", true, "chs", nullptr), "english") == 0);
    CHECK(strcmp(fallout::gameLanguage("english", false, "chs", nullptr), "english") == 0);
    CHECK(strcmp(fallout::gameLanguage("french", false, "chs", nullptr), "french") == 0);
    CHECK(strcmp(fallout::gameLanguage("", false, "chinese", nullptr), "chinese") == 0);
    // A missing config must not become English while Chinese TEXT is present.
    CHECK(strcmp(fallout::gameLanguage("", false, "chinese", "cht"), "cht") == 0);
    CHECK(strcmp(fallout::gameLanguage(nullptr, false, "chs", "traditional-chinese"), "traditional-chinese") == 0);

    CHECK(strcmp(fallout::gameLanguageUiFolder("chs"), "chinese") == 0);
    CHECK(strcmp(fallout::gameLanguageUiFolder("CHS"), "chinese") == 0);
    CHECK(strcmp(fallout::gameLanguageUiFolder("zh-Hans"), "chinese") == 0);
    CHECK(strcmp(fallout::gameLanguageUiFolder("chinese"), "chinese") == 0);
    CHECK(strcmp(fallout::gameLanguageUiFolder("cht"), "cht") == 0);
    CHECK(strcmp(fallout::gameLanguageUiFolder("traditional-chinese"), "cht") == 0);
    CHECK(strcmp(fallout::gameLanguageUiFolder("zh-Hant"), "cht") == 0);
    CHECK(strcmp(fallout::gameLanguageUiFolder("english"), "english") == 0);
    CHECK(strcmp(fallout::gameLanguageUiFolder(nullptr), "english") == 0);

    CHECK(strcmp(fallout::gameLanguageFindTextFolder("chs", onlyBundledChineseFolders, nullptr), "chinese") == 0);
    CHECK(strcmp(fallout::gameLanguageFindTextFolder("zh-Hans", onlyBundledChineseFolders, nullptr), "chinese") == 0);
    CHECK(strcmp(fallout::gameLanguageFindTextFolder("cht", onlyBundledChineseFolders, nullptr), "cht") == 0);
    CHECK(strcmp(fallout::gameLanguageFindTextFolder("traditional-chinese", onlyBundledChineseFolders, nullptr), "cht") == 0);
    CHECK(strcmp(fallout::gameLanguageFindTextFolder("zh-Hant", onlyBundledChineseFolders, nullptr), "cht") == 0);
    CHECK(strcmp(fallout::gameLanguageFindTextFolder("chs", chsFolderPresent, nullptr), "chs") == 0);
    CHECK(fallout::gameLanguageFindTextFolder("chs", noTextFolder, nullptr) == nullptr);
    CHECK(fallout::gameLanguageFindTextFolder("cht", noTextFolder, nullptr) == nullptr);
    CHECK(strcmp(fallout::gameLanguageFindTextFolder("english", englishFolderPresent, nullptr), "english") == 0);

    fprintf(stderr, "game_language_test: ok\n");
    return 0;
}
