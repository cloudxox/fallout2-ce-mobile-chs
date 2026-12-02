#include "game_language.h"

#include <string.h>

namespace fallout {

namespace {

    bool equalIgnoringCase(const char* left, const char* right)
    {
        if (left == nullptr || right == nullptr) {
            return false;
        }
        while (*left != '\0' && *right != '\0') {
            char a = *left++;
            char b = *right++;
            if (a >= 'A' && a <= 'Z') {
                a = static_cast<char>(a - 'A' + 'a');
            }
            if (b >= 'A' && b <= 'Z') {
                b = static_cast<char>(b - 'A' + 'a');
            }
            if (a != b) {
                return false;
            }
        }
        return *left == '\0' && *right == '\0';
    }

    bool oneOf(const char* value, const char* const* names, size_t count)
    {
        if (value == nullptr) {
            return false;
        }
        for (size_t index = 0; index < count; index++) {
            if (equalIgnoringCase(value, names[index])) {
                return true;
            }
        }
        return false;
    }

} // namespace

bool gameLanguageIsChinese(const char* language)
{
    static const char* const names[] = {
        "chinese",
        "chs",
        "simplified",
        "simplified-chinese",
        "zh",
        "zh-cn",
        "zh-hans",
    };
    return oneOf(language, names, sizeof(names) / sizeof(names[0]));
}

bool gameLanguageIsTraditionalChinese(const char* language)
{
    static const char* const names[] = {
        "cht",
        "traditional",
        "traditional-chinese",
        "zh-tw",
        "zh-hk",
        "zh-mo",
        "zh-hant",
    };
    return oneOf(language, names, sizeof(names) / sizeof(names[0]));
}

const char* gameLanguage(const char* configured,
    bool hasConfiguredText,
    const char* simplifiedText,
    const char* traditionalText)
{
    if (gameLanguageIsChinese(configured)) {
        if (hasConfiguredText) {
            return configured;
        }
        if (simplifiedText == nullptr) {
            return traditionalText != nullptr ? traditionalText : configured;
        }
        return simplifiedText;
    }
    if (gameLanguageIsTraditionalChinese(configured)) {
        if (hasConfiguredText) {
            return configured;
        }
        if (traditionalText == nullptr) {
            return simplifiedText != nullptr ? simplifiedText : configured;
        }
        return traditionalText;
    }
    if (configured != nullptr && configured[0] != '\0') {
        return configured;
    }
    // Java's detector checks Traditional first when the config names nothing.
    // English here would hide a Chinese install that simply has no language key.
    if (traditionalText != nullptr) {
        return traditionalText;
    }
    if (simplifiedText != nullptr) {
        return simplifiedText;
    }
    return "english";
}

const char* gameLanguageUiFolder(const char* language)
{
    if (gameLanguageIsTraditionalChinese(language)) {
        return "cht";
    }
    if (gameLanguageIsChinese(language)) {
        return "chinese";
    }
    if (language == nullptr || language[0] == '\0') {
        return "english";
    }
    return language;
}

const char* gameLanguageFindTextFolder(const char* language, GameLanguageFolderExists exists, void* context)
{
    if (exists == nullptr) {
        return nullptr;
    }
    if (language != nullptr && language[0] != '\0' && exists(language, context)) {
        return language;
    }

    static const char* const simplified[] = {
        "chs",
        "chinese",
        "simplified",
        "simplified-chinese",
        "zh",
        "zh-cn",
        "zh-hans",
    };
    static const char* const traditional[] = {
        "cht",
        "traditional",
        "traditional-chinese",
        "zh-tw",
        "zh-hk",
        "zh-mo",
        "zh-hant",
    };
    const char* const* names = nullptr;
    size_t count = 0;
    if (gameLanguageIsTraditionalChinese(language)) {
        names = traditional;
        count = sizeof(traditional) / sizeof(traditional[0]);
    } else if (gameLanguageIsChinese(language)) {
        names = simplified;
        count = sizeof(simplified) / sizeof(simplified[0]);
    } else {
        return nullptr;
    }
    for (size_t index = 0; index < count; index++) {
        if (exists(names[index], context)) {
            return names[index];
        }
    }
    return nullptr;
}

} // namespace fallout
