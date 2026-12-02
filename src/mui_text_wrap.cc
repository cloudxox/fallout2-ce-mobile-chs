#include "mui_text_wrap.h"

namespace fallout {

namespace {

    bool fitsWidth(const std::u32string& value, float width, const MuiTextWidthFunction& widthOf)
    {
        return value.empty() || widthOf(value) <= width;
    }

    // [word] is wider than [width]. Put as many characters as fit on each
    // line. One character that is itself too wide still starts a line, so
    // the caller always moves forward.
    void appendWideWord(std::vector<std::u32string>& lines, std::u32string& line, const std::u32string& word, float width, const MuiTextWidthFunction& widthOf)
    {
        std::u32string chunk;
        for (char32_t character : word) {
            std::u32string next = chunk;
            next.push_back(character);
            if (!chunk.empty() && !fitsWidth(next, width, widthOf)) {
                lines.push_back(chunk);
                chunk.assign(1, character);
            } else {
                chunk = std::move(next);
            }
        }
        line = std::move(chunk);
    }

    void appendWord(std::vector<std::u32string>& lines, std::u32string& line, const std::u32string& word, float width, const MuiTextWidthFunction& widthOf)
    {
        if (word.empty()) {
            if (!line.empty()) {
                std::u32string spaced = line + U" ";
                if (fitsWidth(spaced, width, widthOf)) {
                    line = std::move(spaced);
                }
            }
            return;
        }

        std::u32string candidate = line.empty() ? word : line + U" " + word;
        if (!line.empty() && !fitsWidth(candidate, width, widthOf)) {
            lines.push_back(line);
            line.clear();
            candidate = word;
        }

        if (fitsWidth(candidate, width, widthOf) || word.size() == 1) {
            line = std::move(candidate);
            return;
        }
        appendWideWord(lines, line, word, width, widthOf);
    }

} // namespace

std::vector<std::u32string> muiWrapTextToWidth(const std::u32string& text, float width, const MuiTextWidthFunction& widthOf)
{
    std::vector<std::u32string> lines;
    if (!widthOf) {
        lines.push_back(text);
        return lines;
    }

    size_t start = 0;
    while (start <= text.size()) {
        size_t end = text.find(U'\n', start);
        std::u32string paragraph = text.substr(start, end == std::u32string::npos ? std::u32string::npos : end - start);

        std::u32string line;
        size_t position = 0;
        while (position < paragraph.size()) {
            size_t space = paragraph.find(U' ', position);
            std::u32string word = paragraph.substr(position, space == std::u32string::npos ? std::u32string::npos : space - position);
            position = space == std::u32string::npos ? paragraph.size() : space + 1;
            appendWord(lines, line, word, width, widthOf);
        }
        lines.push_back(line);

        if (end == std::u32string::npos) {
            break;
        }
        start = end + 1;
    }

    return lines;
}

} // namespace fallout
