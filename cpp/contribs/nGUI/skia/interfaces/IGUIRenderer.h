// This header is apart of the BORA Source
// Check LICENSE.md for more information regarding the BORA license.

/* 
 * FileName: IGUIRenderer.h
 * Purpose: Acts as a interface for GUI Renderable classes for SKIA.
 */
#ifdef BORA_UI_SUPPORT
#pragma once
#include "IGUICanvas.h"
#include "IGUISurface.h"
#include "../interfaces/GUISkiaSysInfo.h"
#include "nCommon/Resources.h"
#include "nWindow/bnWindowAbstracts.h"

class ITexture;

class IGUIRenderer {
public:
    IGUIRenderer() = default;
    virtual ~IGUIRenderer() = default;

    virtual IGUISurface* createFrameSurface(const UXRect& rect, ResourceHandle<ITexture> texture = nullptr) = 0;
    virtual IGUISurface* createFrameSurface(ResourceHandle<ITexture> texture = nullptr) = 0;
    virtual IGUISurface* getLastFrameSurface() = 0;

    virtual void onMouseMove(const Vec2& /*pos*/) const = 0;
    virtual void onMouseClick(const Vec2& /*pos*/, int /*button*/) const = 0;
    virtual void onMouseRelease(const Vec2& /*pos*/, int /*button*/) const = 0;
    virtual void onMouseLeave() const = 0;
    virtual void onKeyPress(int /*keyCode*/) const = 0;

    virtual void updateElements(float dt) const = 0;
    virtual void renderElements() const = 0;

    // virtual void draw() = 0;
    virtual bool isCPU() = 0;
    virtual void endframe() = 0;
    virtual void finalizeResources() = 0;
    virtual void OnResize() = 0;

};
#endif