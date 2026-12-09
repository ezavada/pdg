#ifndef PDG_TEXT_LAYOUT_H_INCLUDED
#define PDG_TEXT_LAYOUT_H_INCLUDED

#include <algorithm>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>
#include <utility>

namespace pdg {

/** A retained line in local View coordinates, before scrolling.
 * Source offsets are UTF-8 byte indices at code point boundaries.
 */
struct TextLayoutLine {
    std::string text;
    std::size_t start = 0, end = 0;
    float width = 0, x = 0, y = 0, baseline = 0, height = 0;
    std::vector<std::size_t> offsets;
    std::vector<float> advances;
};
struct MessageTextLayout {
    std::vector<TextLayoutLine> lines;
    float width = 0, height = 0, contentHeight = 0, lineHeight = 0;
};
struct TextHit {
    int lineIndex = -1;
    std::size_t characterIndex = 0;
};

namespace app {
/** Measure wrapped lines without a Port dependency. Newlines, CRLF and the
 * legacy '|' separator preserve empty paragraphs. Narrow widths still progress.
 * This is code point wrapping, without shaping or Unicode line-break rules.
 */
template <typename Measure>
std::vector<TextLayoutLine> layoutText(std::string_view text, float width, bool wrap, Measure measure)
{
    std::vector<TextLayoutLine> lines;
    if (text.empty()) return lines;
    const auto nextCodePoint = [&](std::size_t index) {
        ++index;
        while (index < text.size() && (static_cast<unsigned char>(text[index]) & 0xc0) == 0x80) ++index;
        return index;
    };
    const auto emit = [&](std::size_t from, std::size_t to) {
        TextLayoutLine line;
        line.text = std::string(text.substr(from, to - from));
        line.start = from; line.end = to;
        line.offsets.push_back(from); line.advances.push_back(0);
        for (std::size_t end = from; end < to;) {
            end = nextCodePoint(end);
            line.offsets.push_back(end);
            line.advances.push_back(measure(text.substr(from, end - from)));
        }
        line.width = line.advances.back();
        lines.push_back(std::move(line));
    };
    const auto paragraph = [&](std::size_t from, std::size_t to) {
        if (!wrap || from == to) { emit(from, to); return; }
        while (from < to) {
            std::size_t end = from, breakAt = from;
            while (end < to) {
                const std::size_t next = nextCodePoint(end);
                const float measured = measure(text.substr(from, next - from));
                if (measured > width && end > from) break;
                if (text[end] == ' ' || text[end] == '\t') breakAt = next;
                end = next;
                if (measured > width) break;
            }
            if (end < to && breakAt > from) end = breakAt;
            std::size_t trimmed = end;
            if (end < to) while (trimmed > from && (text[trimmed-1] == ' ' || text[trimmed-1] == '\t')) --trimmed;
            emit(from, trimmed);
            from = end;
            while (from < to && (text[from] == ' ' || text[from] == '\t')) ++from;
        }
    };
    std::size_t start = 0;
    for (std::size_t i = 0; i < text.size(); ++i) {
        if (text[i] != '\n' && text[i] != '\r' && text[i] != '|') continue;
        paragraph(start, i);
        if (text[i] == '\r' && i + 1 < text.size() && text[i+1] == '\n') ++i;
        start = i + 1;
    }
    paragraph(start, text.size());
    return lines;
}
} // namespace app
} // namespace pdg
#endif
