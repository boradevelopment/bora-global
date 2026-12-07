// This source is apart of the BORA Source
// Check LICENSE.md for more information regarding the BORA license.
#include "UXContextMenu.h"
#include <algorithm>

#include "nGUI/skia/common/UXUtilities.h"

UXContextMenu::UXContextMenu(IGUICanvas* canvas, IGUIFont* font)
    : IGUIElement(canvas), font_(font) {
    visible = false;
    theme_ = UXContextMenuTheme{
        .bgColor           = Color4f{0.0f, 0.0f, 0.0f, 1.0f},
        .outlineColor      = Color4f{1.0f, 1.0f, 1.0f, 0.85f},
        .hoverColor        = Color4f{1.0f, 1.0f, 1.0f, 0.12f},
        .textColor         = Color4f{1.0f, 1.0f, 1.0f, 1.0f},
        .disabledTextColor = Color4f{1.0f, 1.0f, 1.0f, 0.45f},
        .separatorColor    = Color4f{1.0f, 1.0f, 1.0f, 0.20f},
    };
}

void UXContextMenu::setItems(std::vector<UXContextMenuItem> items) {
    items_ = std::move(items);
    hoveredIndex_ = -1;
    rebuildLayout();
}

void UXContextMenu::addItem(UXContextMenuItem item) {
    items_.push_back(std::move(item));
    rebuildLayout();
}

void UXContextMenu::clearItems() {
    items_.clear();
    rows_.clear();
    hoveredIndex_ = -1;
    bounds = UXRect{};
}

void UXContextMenu::setTheme(const UXContextMenuTheme& theme) {
    theme_ = theme;
}

void UXContextMenu::setStyle(const UXContextMenuStyle& style) {
    style_ = style;
    rebuildLayout();
}

void UXContextMenu::setViewportSize(float winWidth, float winHeight) {
    winWidth_ = winWidth;
    winHeight_ = winHeight;
    rebuildLayout();
}

void UXContextMenu::openAt(Vec2 anchorPos) {
    anchorPos_ = anchorPos;
    open_ = true;
    visible = true;
    hoveredIndex_ = -1;
    rebuildLayout();
    onMouseMove(anchorPos_);
}

void UXContextMenu::close() {
    open_ = false;
    visible = false;
    hoveredIndex_ = -1;
}

bool UXContextMenu::rectContains(const UXRect& rect, const Vec2& pt) {
    return pt.x >= rect.left && pt.x <= rect.right &&
           pt.y >= rect.top  && pt.y <= rect.bottom;
}

void UXContextMenu::rebuildLayout() {
    rows_.clear();

    float totalHeight = style_.padY * 2.0f;
    for (const auto& item : items_) {
        totalHeight += style_.itemHeight + (item.separatorAfter ? style_.sepHeight : 0.0f);
    }

    float left = anchorPos_.x;
    float top  = anchorPos_.y;

    if (winWidth_ > 0.0f && left + style_.menuWidth > winWidth_) {
        left = std::max(0.0f, winWidth_ - style_.menuWidth);
    }
    if (winHeight_ > 0.0f && top + totalHeight > winHeight_) {
        top = std::max(0.0f, winHeight_ - totalHeight);
    }
    if (left < 0.0f) left = 0.0f;
    if (top < 0.0f)  top  = 0.0f;

    bounds = UXRect{left, top, left + style_.menuWidth, top + totalHeight};

    float yCursor = top + style_.padY;
    for (size_t i = 0; i < items_.size(); ++i) {
        const auto& item = items_[i];
        UXRect rowRect{
            left + 4.0f,
            yCursor,
            left + style_.menuWidth - 4.0f,
            yCursor + style_.itemHeight
        };
        rows_.push_back(RowLayout{i, rowRect});

        yCursor += style_.itemHeight;
        if (item.separatorAfter) {
            yCursor += style_.sepHeight;
        }
    }
}

bool UXContextMenu::onMouseMove(const Vec2& pos) {
    if (!open_ || !visible || !enabled) {
        hoveredIndex_ = -1;
        return false;
    }

    hoveredIndex_ = -1;
    for (const auto& row : rows_) {
        const auto& item = items_[row.itemIndex];
        if (item.enabled && rectContains(row.rowRect, pos)) {
            hoveredIndex_ = static_cast<int>(row.itemIndex);
            break;
        }
    }

    return rectContains(bounds, pos);
}

bool UXContextMenu::onMouseClick(const Vec2& pos, int button) {
    if (!open_ || !visible || !enabled) {
        return false;
    }

    // Left click (button 1 in X11) selects an item or closes if outside
    if (!rectContains(bounds, pos)) {
        close();
        return false;
    }

    if (button == 1) {
        for (const auto& row : rows_) {
            const auto& item = items_[row.itemIndex];
            if (item.enabled && rectContains(row.rowRect, pos)) {
                auto callback = item.onSelect;
                close();
                if (callback) {
                    callback();
                }
                return true;
            }
        }
    }

    // Consume click inside menu bounds so underlying elements don't receive it
    return true;
}

bool UXContextMenu::onMouseRelease(const Vec2& pos, int /*button*/) {
    if (!open_ || !visible || !enabled) {
        return false;
    }
    return rectContains(bounds, pos);
}

void UXContextMenu::onMouseLeave() {
    hoveredIndex_ = -1;
}

bool UXContextMenu::onKeyPress(int /*keyCode*/) {
    if (!open_ || !visible || !enabled) {
        return false;
    }
    // Optional: close on Escape if you map a key code here
    return false;
}

void UXContextMenu::render() {
    if (!open_ || !visible || !canvas_ || items_.empty()) {
        return;
    }

    canvas_->Save();

    UXRect outlineRect{
        bounds.left   + 0.5f,
        bounds.top    + 1.5f,
        bounds.right  - 0.5f,
        bounds.bottom - 1.5f
    };

    canvas_->DrawRoundRect(bounds, style_.cornerR, style_.cornerR,
                           UXUtilities::makePaint(theme_.outlineColor, true, 1.0f, true));
    canvas_->DrawRoundRect(outlineRect, style_.cornerR, style_.cornerR,
                           UXUtilities::makePaint(theme_.bgColor, false, 1.0f, true));

    for (const auto& row : rows_) {
        const auto& item = items_[row.itemIndex];
        bool hovered = item.enabled && (hoveredIndex_ == static_cast<int>(row.itemIndex));

        if (hovered) {
            canvas_->DrawRoundRect(row.rowRect, 4.0f, 4.0f,
                                   UXUtilities::makePaint(theme_.hoverColor, true, 1.0f, true));
        }

        GUIPaint textPaint = UXUtilities::makePaint(
            item.enabled ? theme_.textColor : theme_.disabledTextColor,
            true, 1.0f, true);
        float textY = row.rowRect.top + style_.itemHeight * 0.65f;

        canvas_->DrawTextString(item.label.c_str(), font_,
                                Vec2{bounds.left + style_.padX, textY}, textPaint);

        if (item.separatorAfter) {
            float sepY = row.rowRect.bottom + style_.sepHeight * 0.5f;
            canvas_->DrawLine(
                Vec2{bounds.left + 8.0f, sepY},
                Vec2{bounds.right - 8.0f, sepY},
                UXUtilities::makePaint(theme_.separatorColor, false, 1.0f, false)
            );
        }
    }

    canvas_->Restore();
}