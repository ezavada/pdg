// -----------------------------------------------
// MessageView.cpp
// 
// Implementation for drawing a card selection dialog
//
// Written by Ed Zavada, 2004-2012
// Copyright (c) 2012, Dream Rock Studios, LLC
//
// Permission is hereby granted, free of charge, to any person obtaining a
// copy of this software and associated documentation files (the
// "Software"), to deal in the Software without restriction, including
// without limitation the rights to use, copy, modify, merge, publish,
// distribute, sublicense, and/or sell copies of the Software, and to permit
// persons to whom the Software is furnished to do so, subject to the
// following conditions:
//
// The above copyright notice and this permission notice shall be included
// in all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
// OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
// MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN
// NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
// DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
// OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
// USE OR OTHER DEALINGS IN THE SOFTWARE.
//
// -----------------------------------------------

#include "pdg/msvcfix.h"  // fix non-standard MSVC

#include "pdg/framework.h"
#include "pdg/app/MessageView.h"
#include "pdg/sys/attributes.h"

#ifndef MESSAGE_TEXT_COLOR
  #define MESSAGE_TEXT_COLOR PDG_BLACK_COLOR
#endif

namespace pdg {


const int MESSAGE_TEXT_SIZE  = 18;

MessageView::MessageView(Controller* controller, const Rect& viewRect, std::string& message) :
	View(controller, viewRect), mMessageString(message)
{
}

MessageView::~MessageView()
{
}


Attributes MessageView::textAttributes() const
{
    return getDrawingAttributes(Attributes().textSize(MESSAGE_TEXT_SIZE)
        .textStyle(textStyle_Plain).fillColor(MESSAGE_TEXT_COLOR), true);
}

const MessageTextLayout& MessageView::ensureTextLayout()
{
    syncViewArea();
    const Attributes attrs = textAttributes();
    const int size = attrs.getTextSize(), style = attrs.getTextStyle();
    Font* font = attrs.getFont() ? attrs.getFont() : mPort->getCurrentFont(style);
    const float width = std::max(0.0f, float(mViewArea.width() - mMargins.left - mMargins.right));
    const float height = std::max(0.0f, float(mViewArea.height() - mMargins.top - mMargins.bottom));
    if (!mLayoutValid || mTextLayout.width != width || mTextLayout.height != height ||
        mLayoutFont != font || mLayoutSize != size || mLayoutStyle != style) {
        Font* saved = mPort->getCurrentFont(style);
        if (saved) saved->addRef();
        struct FontScope {
            Port* port; Font* saved; int style;
            ~FontScope() { if (saved) { port->setFontForStyle(saved, style); saved->release(); } }
        } scope{mPort, saved, style};
        if (attrs.getFont()) mPort->setFontForStyle(font, style);
        MessageTextLayout layout;
        layout.width = width; layout.height = height;
        layout.lineHeight = std::max(1.0f, font->getFontHeight(size, style) +
            font->getFontLeading(size, style) + mLineSpacing);
        layout.lines = app::layoutText(mMessageString, width, mWordWrap,
            [&](std::string_view text) {
                return mPort->getTextWidth(text.data(), size, style, static_cast<int>(text.size()));
            });
        if (mMaxLines > 0 && layout.lines.size() > static_cast<std::size_t>(mMaxLines))
            layout.lines.resize(mMaxLines);
        for (std::size_t i = 0; i < layout.lines.size(); ++i) {
            auto& line = layout.lines[i];
            line.x = mMargins.left + ((mAlignment & textStyle_Centered) ? (width - line.width) / 2 :
                (mAlignment & textStyle_RightJustified) ? width - line.width : 0);
            line.y = mMargins.top + i * layout.lineHeight;
            line.baseline = line.y + font->getFontAscent(size, style);
            line.height = layout.lineHeight;
        }
        layout.contentHeight = layout.lines.size() * layout.lineHeight;
        mTextLayout = std::move(layout);
        mLayoutFont = font; mLayoutSize = size; mLayoutStyle = style; mLayoutValid = true;
    }
    mScrollOffset = std::clamp(mScrollOffset, 0.0f,
        std::max(0.0f, mTextLayout.contentHeight - mTextLayout.height));
    return mTextLayout;
}

MessageTextLayout MessageView::getTextLayout() { return ensureTextLayout(); }
void MessageView::setScrollOffset(float offset) {
    const auto& layout = ensureTextLayout();
    mScrollOffset = std::clamp(offset, 0.0f, std::max(0.0f, layout.contentHeight - layout.height));
}
float MessageView::getScrollOffset() { ensureTextLayout(); return mScrollOffset; }
bool MessageView::isScrollingNeeded() {
    const auto& layout = ensureTextLayout(); return layout.contentHeight > layout.height;
}

TextHit MessageView::getTextHit(const Point& screenPoint)
{
    const auto& layout = ensureTextLayout();
    const Point point = globalToLocal(screenPoint);
    if (!pointInViewVisibleArea(screenPoint) || point.y < mMargins.top ||
        point.y >= mMargins.top + layout.height || point.x < mMargins.left ||
        point.x >= mMargins.left + layout.width) return {};
    const int index = static_cast<int>((point.y + mScrollOffset - mMargins.top) / layout.lineHeight);
    if (index < 0 || index >= static_cast<int>(layout.lines.size())) return {};
    const auto& line = layout.lines[index];
    if (point.x < line.x || point.x > line.x + line.width) return {};
    std::size_t boundary = 0;
    const float x = point.x - line.x;
    while (boundary + 1 < line.advances.size() &&
        x >= (line.advances[boundary] + line.advances[boundary+1]) / 2) ++boundary;
    return {index, line.offsets[boundary]};
}

void MessageView::drawSelf()
{
    const auto& layout = ensureTextLayout();
    Attributes attrs = textAttributes();
    attrs.textStyle(attrs.getTextStyle() & ~(textStyle_Centered | textStyle_RightJustified));
    const Rect saved = mPort->getClipRect();
    const Rect textArea(mViewArea.left + mMargins.left, mViewArea.top + mMargins.top,
        mViewArea.left + mMargins.left + layout.width, mViewArea.top + mMargins.top + layout.height);
    struct ClipScope { Port* port; Rect saved; ~ClipScope() { port->setClipRect(saved); } } scope{mPort, saved};
    mPort->setClipRect(saved.intersection(textArea));
    for (const auto& line : layout.lines) {
        const float y = line.y - mScrollOffset;
        if (y + line.height <= mMargins.top || y >= mMargins.top + layout.height) continue;
        mPort->drawText(line.text.c_str(), Point(mViewArea.left + line.x,
            mViewArea.top + line.baseline - mScrollOffset), attrs);
    }
}

} // namespace pdg
