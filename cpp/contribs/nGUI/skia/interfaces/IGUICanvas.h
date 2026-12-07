// Apart of the BORA Source which uses the TAOSU License
// Check LICENSE.md for more information regarding the BORA license.
/*
 * FileName: IGUICanvas.h
 * Purpose: ?
*/
#pragma once
#include <ranges>

#include "GUIAbstractions.h"
#include "IGUIElement.h"
#include "font/IGUIFontTextBlob.h"
#include "font/IGUIFont.h"
#include "nCommon/Resources.h"
#include "nWindow/bnWindowAbstracts.h"

class IGUICanvas {
public:
    virtual ~IGUICanvas() = default;

    // Elements
    // THey need to be completely owned by the Canvas
    template <typename T, typename... Args>
    T* addIDElement(sString id, Args&&... args) {
    static_assert(std::is_base_of_v<IGUIElement, T>,
                      "T must derive from IGUIElement");
    static_assert(std::is_constructible_v<T, IGUICanvas*, Args...>,
                  "T must be constructible from the provided arguments");
    auto ptr = std::make_unique<T>(this, std::forward<Args>(args)...);
    ptr->id = id;
    T* raw = ptr.get();
    elements_.push_back(std::move(ptr));
    return raw;
    }

    template <typename T, typename... Args>
    T* addElement(Args&&... args) {
        return addIDElement<T>(std::string{}, std::forward<Args>(args)...);
    }

    [[nodiscard]] bool hasElement(std::string_view id) const {
        return findElement(id) != nullptr;
    }

    [[nodiscard]] IGUIElement* findElement(std::string_view id) const {
        if (id.empty()) {
            return nullptr;
        }
        auto it = std::find_if(elements_.begin(), elements_.end(),
                               [id](const auto& elem) {
                                   return elem && elem->id == id;
                               });
        return (it != elements_.end()) ? it->get() : nullptr;
    }

    template <typename T>
    [[nodiscard]] T* findElementAs(std::string_view id) const {
        static_assert(std::is_base_of_v<IGUIElement, T>,
                      "T must derive from IGUIElement");
        return dynamic_cast<T*>(findElement(id));
    }

    virtual bool onMouseMove(const Vec2& position) {
        for (auto & element : std::views::reverse(elements_)) {
            if (!element || !element->visible || !element->enabled) {
                continue;
            }

            if (element->onMouseMove(position)) {
                return true;
            }
        }
        return false;
    }

    virtual bool onMouseClick(const Vec2& position, int button) {
        for (auto & element : std::views::reverse(elements_)) {
            if (!element || !element->visible || !element->enabled) {
                continue;
            }

            if (element->onMouseClick(position, button)) {
                return true;
            }
        }
        return false;
    }

    virtual bool onMouseRelease(const Vec2& pos, int button) {
        for (auto & element : std::views::reverse(elements_)) {
            if (!element || !element->visible || !element->enabled) {
                continue;
            }

            if (element->onMouseRelease(pos, button)) {
                return true;
            }
        }
        return false;
    }

    virtual void onMouseLeave() {
        for (auto & element : std::views::reverse(elements_)) {
            if (element) {
                element->onMouseLeave();
            }
        }
    }

    virtual bool onKeyPress(int keyCode) {
        for (auto & element : std::views::reverse(elements_)) {
            if (!element || !element->visible || !element->enabled) {
                continue;
            }

            if (element->onKeyPress(keyCode)) {
                return true;
            }
        }
        return false;
    }

    virtual void updateAll(float dt) const {
        for (const auto& element : elements_) {
            if (element && element->visible) {
                element->update(dt);
            }
        }
    }

    virtual void renderAll() const {
        for (const auto& element : elements_) {
            if (element && element->visible) {
                element->render();
            }
        }
    }

    // Transform & State Management
    virtual void Save() = 0;
    virtual void Restore() = 0;
    virtual void Translate(float dx, float dy) = 0;
    virtual void Rotate(float degrees) = 0;
    virtual void Scale(float sx, float sy) = 0;

    // Basic Primitives
    virtual void Clear(const Color4f& color) = 0;
    virtual void DrawRect(const UXRect& rect, const GUIPaint& paint) = 0;
    virtual void DrawRoundRect(const UXRect& rect, float rx, float ry, const GUIPaint& paint) = 0;
    virtual void DrawCircle(Vec2 center, float radius, const GUIPaint& paint) = 0;
    virtual void DrawLine(Vec2 p0, Vec2 p1, const GUIPaint& paint) = 0;

    // Text & Utilities
    virtual void DrawTextString(std::string_view text, IGUIFont* font, Vec2 point, const GUIPaint& paint) = 0;
    virtual void DrawTextBlob(ResourceHandle<IGUIFontTextBlob> blob, Vec2 point, const GUIPaint& paint) = 0;
    virtual void ClipRect(const UXRect& rect, bool antiAlias = false) = 0;

    // Native Escape Hatch (for backend-specific extensions)
    [[nodiscard]] virtual void* GetNativeHandle() const = 0;

protected:
    sVec<sUniquePointer<IGUIElement>> elements_;
    sUnorderedMap<sString, IGUIElement*> elementLookup_;
};
