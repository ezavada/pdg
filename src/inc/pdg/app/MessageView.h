// -----------------------------------------------
// MessageView.h
// 
// Definitions for a view that can draw a text message
//
// Copyright (c) 2004, Pixel Dust Games, LLC. 
// All Rights Reserved.
// -----------------------------------------------

#ifndef PDG_MESSAGEVIEW_H_INCLUDED
#define PDG_MESSAGEVIEW_H_INCLUDED

#include "pdg/app/View.h"
#include "pdg/app/TextLayout.h"

#include <string>

namespace pdg {

class MessageView : public View
{
public:

	MessageView(Controller* controller, const Rect& viewRect, std::string& message);
	~MessageView();

	void drawSelf();

    /** Replace the message. The next layout query or draw reflows it. */
    void setMessage(const std::string& message) { mMessageString = message; mLayoutValid = false; }
    const std::string& getMessage() const { return mMessageString; }
    void setWordWrap(bool wrap) { mWordWrap = wrap; mLayoutValid = false; }
    bool getWordWrap() const { return mWordWrap; }
    /** Use textStyle_LeftJustified, Centered or RightJustified. */
    void setTextAlignment(int alignment) { mAlignment = alignment; mLayoutValid = false; }
    int getTextAlignment() const { return mAlignment; }
    void setLineSpacing(float spacing) { mLineSpacing = spacing; mLayoutValid = false; }
    void setMaxLines(int count) { mMaxLines = std::max(0, count); mLayoutValid = false; }
    /** Margins are local distances from the four edges. */
    void setMargins(float left, float top, float right, float bottom) {
        mMargins = Rect(left, top, right, bottom); mLayoutValid = false;
    }
    /** Return an independent snapshot with local coordinates before scrolling. */
    MessageTextLayout getTextLayout();
    /** Nearest UTF-8 source byte boundary in a visible line; lineIndex=-1 on a miss.
     * @param screenPoint Point in Port coordinates, including View transforms.
     */
    TextHit getTextHit(const Point& screenPoint);
    void setScrollOffset(float offset);
    float getScrollOffset();
    bool isScrollingNeeded();

private:
    const MessageTextLayout& ensureTextLayout();
    Attributes textAttributes() const;
    std::string mMessageString;
    MessageTextLayout mTextLayout;
    bool mLayoutValid = false, mWordWrap = true;
    int mAlignment = textStyle_Centered, mMaxLines = 0;
    float mLineSpacing = 0, mScrollOffset = 0;
    Rect mMargins = Rect(10, 10, 10, 10);
    Font* mLayoutFont = nullptr; // comparison only; never dereferenced
    int mLayoutSize = 0, mLayoutStyle = 0;
};

} // close namespace pdg

#endif // PDG_MESSAGEVIEW_H_INCLUDED
