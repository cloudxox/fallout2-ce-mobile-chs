// The default dialog buttons must use the game's Chinese translations rather
// than English literals when the game has no DBOX.MSG translation.

#include <stdio.h>
#include <stdlib.h>

#include <cstring>
#include <fstream>
#include <iterator>
#include <string>

#include "cjk_charset.h"
#include "game_language.h"

using namespace fallout;

#define CHECK(condition)                                                  \
    do {                                                                  \
        if (!(condition)) {                                               \
            fprintf(stderr, "FAIL: line %d: %s\n", __LINE__, #condition); \
            exit(EXIT_FAILURE);                                           \
        }                                                                 \
    } while (false)

namespace {

std::string readFile(const char* path)
{
    std::ifstream file(path, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(file), {});
}

std::string messageText(const std::string& messages, int id)
{
    const std::string prefix = "{" + std::to_string(id) + "}{}{";
    const size_t start = messages.find(prefix);
    if (start == std::string::npos) {
        return {};
    }
    const size_t textStart = start + prefix.size();
    const size_t end = messages.find('}', textStart);
    return end == std::string::npos ? std::string() : messages.substr(textStart, end - textStart);
}

bool bundledUiFolders(const char* folder, void*)
{
    return std::strcmp(folder, "chinese") == 0 || std::strcmp(folder, "cht") == 0;
}

} // namespace

int main(int argc, char** argv)
{
    CHECK(argc == 4);

    const std::string source = readFile(argv[1]);
    CHECK(source.find("muiText(yesNo ? 1180 : 123") != std::string::npos);
    CHECK(source.find("muiText(1181, \"NO\")") != std::string::npos);

    const std::string traditional = readFile(argv[2]);
    CHECK(cjkDecodeString(messageText(traditional, 1180).c_str(), CjkEncoding::Big5) == U"是");
    CHECK(cjkDecodeString(messageText(traditional, 1181).c_str(), CjkEncoding::Big5) == U"否");

    const std::string simplified = readFile(argv[3]);
    CHECK(cjkDecodeString(messageText(simplified, 1180).c_str(), CjkEncoding::Gbk) == U"是");
    CHECK(cjkDecodeString(messageText(simplified, 1181).c_str(), CjkEncoding::Gbk) == U"否");

    // language=chs has no text/chs UI file in the bundle. It must resolve to
    // text/chinese and show that file's button, not the English fallback.
    const char* simplifiedFolder = gameLanguageFindTextFolder("chs", bundledUiFolders, nullptr);
    CHECK(simplifiedFolder != nullptr);
    CHECK(std::strcmp(simplifiedFolder, "chinese") == 0);
    CHECK(cjkDecodeString(messageText(simplified, 214).c_str(), CjkEncoding::Gbk) == U"继续游戏");
    CHECK(cjkDecodeString(messageText(simplified, 214).c_str(), CjkEncoding::Gbk) != U"Continue");

    const char* traditionalFolder = gameLanguageFindTextFolder("traditional-chinese", bundledUiFolders, nullptr);
    CHECK(traditionalFolder != nullptr);
    CHECK(std::strcmp(traditionalFolder, "cht") == 0);
    CHECK(std::strcmp(gameLanguageFindTextFolder("zh-Hant", bundledUiFolders, nullptr), "cht") == 0);
    CHECK(cjkDecodeString(messageText(traditional, 214).c_str(), CjkEncoding::Big5) == U"繼續遊戲");
    CHECK(cjkDecodeString(messageText(traditional, 214).c_str(), CjkEncoding::Big5) != U"Continue");

    printf("chinese_ui_localization_test: ok\n");
    return 0;
}
