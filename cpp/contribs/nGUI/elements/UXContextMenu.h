// This header is apart of the BORA Source
// Check LICENSE.md for more information regarding the BORA license.
/*
 * FileName: UXContextMenu.h
 * Purpose: A Generic context menu class
*/
#pragma once
#include "nGUI/skia/interfaces/IGUICanvas.h"

#pragma once

#include <cstddef>
#include <functional>
#include <string>
#include <vector>

class IGUICanvas;
class IGUIFont;
struct Vec2;
struct UXRect;
struct Color4f;

struct UXContextMenuItem {
    std::string label;
    int id = -1;
    bool separatorAfter = false;
    bool enabled = true;
    std::function<void()> onSelect;
};

struct UXContextMenuTheme {
    Color4f bgColor;
    Color4f outlineColor;
    Color4f hoverColor;
    Color4f textColor;
    Color4f disabledTextColor;
    Color4f separatorColor;
};

struct UXContextMenuStyle {
    float itemHeight = 28.0f;
    float sepHeight  = 9.0f;
    float padY       = 4.0f;
    float padX       = 12.0f;
    float menuWidth  = 180.0f;
    float cornerR    = 6.0f;
};

class UXContextMenu : public IGUIElement {
public:
    UXContextMenu(IGUICanvas* canvas, IGUIFont* font = nullptr);

    void setItems(std::vector<UXContextMenuItem> items);
    void addItem(UXContextMenuItem item);
    void clearItems();

    void setTheme(const UXContextMenuTheme& theme);
    void setStyle(const UXContextMenuStyle& style);
    void setViewportSize(float winWidth, float winHeight);

    void openAt(Vec2 anchorPos);
    void close();
    bool isOpen() const { return open_; }

    bool onMouseMove(const Vec2& pos) override;
    bool onMouseClick(const Vec2& pos, int button) override;
    bool onMouseRelease(const Vec2& pos, int button) override;
    void onMouseLeave() override;
    bool onKeyPress(int keyCode) override;

    void render() override;

private:
    struct RowLayout {
        size_t itemIndex = 0;
        UXRect rowRect{};
    };

    void rebuildLayout();
    static bool rectContains(const UXRect& rect, const Vec2& pt);

    IGUIFont* font_ = nullptr;

    std::vector<UXContextMenuItem> items_;
    std::vector<RowLayout> rows_;

    UXContextMenuTheme theme_{};
    UXContextMenuStyle style_{};

    Vec2 anchorPos_{0.0f, 0.0f};
    float winWidth_ = 0.0f;
    float winHeight_ = 0.0f;
    int hoveredIndex_ = -1;
    bool open_ = false;
};