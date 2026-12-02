#ifndef FALLOUT_MUI_TEXT_WRAP_H_
#define FALLOUT_MUI_TEXT_WRAP_H_

#include <functional>
#include <string>
#include <vector>

namespace fallout {

using MuiTextWidthFunction = std::function<float(const std::u32string& text)>;

// Lines of [text] that fit [width], measured by [widthOf].
// Newlines are hard breaks. Spaces stay the break between words.
// A word, or a whole run with no spaces, that is wider than [width]
// continues on the next line at a character boundary.
std::vector<std::u32string> muiWrapTextToWidth(const std::u32string& text, float width, const MuiTextWidthFunction& widthOf);

} // namespace fallout

#endif /* FALLOUT_MUI_TEXT_WRAP_H_ */
