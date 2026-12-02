#include "ViewUtils.h"
#include "pdg/app/TextLayout.h"

#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

namespace {

using Lines = std::vector<std::string>;

Lines wrap(const char* text, int width)
{
    Lines lines;
    const int count = pdg::app::forEachWrappedLine(
        text,
        width,
        [](std::string_view, std::size_t length) {
            return static_cast<int>(length);
        },
        [&lines](std::string_view line) {
            lines.emplace_back(line);
        });

    if (count != static_cast<int>(lines.size())) {
        std::cerr << "line count did not match emitted lines\n";
        std::exit(EXIT_FAILURE);
    }
    return lines;
}

void expectLines(const char* testName, const Lines& actual, const Lines& expected)
{
    if (actual == expected) {
        return;
    }

    std::cerr << testName << " failed\n  expected:";
    for (std::string_view line : expected) {
        std::cerr << " [" << line << ']';
    }
    std::cerr << "\n  actual:  ";
    for (std::string_view line : actual) {
        std::cerr << " [" << line << ']';
    }
    std::cerr << '\n';
    std::exit(EXIT_FAILURE);
}

} // namespace

int main()
{
    expectLines("null text", wrap(nullptr, 10), {});
    expectLines("empty text", wrap("", 10), {""});
    expectLines("text that fits", wrap("settlers", 10), {"settlers"});
    expectLines("hard line breaks", wrap("one|two|three", 20), {"one", "two", "three"});
    expectLines("leading hard line break", wrap("|two", 20), {"", "two"});
    expectLines("word wrapping", wrap("alpha beta", 6), {"alpha ", "beta"});
    expectLines("hyphen wrapping", wrap("well-known", 5), {"well-", "known"});
    expectLines("long word wrapping", wrap("abcdef", 3), {"abc", "def"});
    expectLines("narrow area still progresses", wrap("abc", 0), {"a", "b", "c"});

    const auto retainedWrap = [](std::string_view text, float width, bool wrapping = true) {
        return pdg::app::layoutText(text, width, wrapping, [](std::string_view value) {
            float width = 0;
            for (unsigned char byte : value) if ((byte & 0xc0) != 0x80) ++width;
            return width;
        });
    };
    const auto expectRetained = [&](const char* name, std::string_view text, float width,
        const Lines& expected, bool wrapping = true) {
        const auto layout = retainedWrap(text, width, wrapping);
        Lines actual;
        for (const auto& line : layout) {
            actual.push_back(line.text);
            if (line.text != text.substr(line.start, line.end - line.start) ||
                line.offsets.front() != line.start || line.offsets.back() != line.end ||
                line.width != line.advances.back()) std::exit(EXIT_FAILURE);
        }
        expectLines(name, actual, expected);
    };
    expectRetained("retained empty", "", 5, {});
    expectRetained("retained words", "alpha beta", 5, {"alpha", "beta"});
    expectRetained("retained hard breaks", "a\r\n\nb\n", 5, {"a", "", "b", ""});
    expectRetained("legacy pipe breaks", "a|b|", 5, {"a", "b", ""});
    expectRetained("retained long words", "abcdef", 2, {"ab", "cd", "ef"});
    expectRetained("UTF-8 boundaries", "😀😀😀", 2, {"😀😀", "😀"});
    expectRetained("retained zero width", "😀a", 0, {"😀", "a"});
    expectRetained("no wrapping", "abc def\nghi", 1, {"abc def", "ghi"}, false);
    const auto unicode = retainedWrap("a\n😀😀", 1);
    if (unicode[1].start != 2 || unicode[1].end != 6 || unicode[2].start != 6)
        std::exit(EXIT_FAILURE);
    std::cout << "ViewUtils tests passed\n";
    return EXIT_SUCCESS;
}
