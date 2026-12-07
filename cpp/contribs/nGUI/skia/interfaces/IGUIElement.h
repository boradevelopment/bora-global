// This header is apart of the BORA Source
// Check LICENSE.md for more information regarding the BORA license.
/*
 * FileName: IGUIElement.h
 * Purpose: An element
*/
#pragma once
#include "GUIAbstractions.h"

class IGUICanvas;

class IGUIElement {
public:
    IGUIElement(IGUICanvas* canvas) : canvas_(canvas) {};
    virtual void changeCanvas(IGUICanvas* canvas)
    {
        canvas_ = canvas;
    }

    virtual ~IGUIElement() = default;

    // Manual input / window event hooks
    virtual bool onMouseMove(const Vec2& /*pos*/) { return false; }
    virtual bool onMouseClick(const Vec2& /*pos*/, int /*button*/) { return false; }
    virtual bool onMouseRelease(const Vec2& /*pos*/, int /*button*/) { return false; }
    virtual void onMouseLeave() {}
    virtual bool onKeyPress(int /*keyCode*/) { return false; }

    virtual void update(float dt) {}
    virtual void render() = 0;

    UXRect bounds{};
    bool visible = true;
    bool enabled = true;
    sString id;
protected:
    IGUICanvas* canvas_{};
};
