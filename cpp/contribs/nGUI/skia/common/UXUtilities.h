// This header is apart of the BORA Source
// Check LICENSE.md for more information regarding the BORA license.
/*
 * FileName: UXUtilities.h
 * Purpose: ?
*/
#pragma once
#include "nGUI/skia/interfaces/GUIAbstractions.h"

namespace UXUtilities
{
    inline auto makePaint = [](Color4f color, bool aa = true, float strokeWidth = 0.0f, bool fill = true) {
        GUIPaint p;
        p.isAntiAlias = aa;
        p.color = color;

        if (fill) {
            p.isStroke = false;
        }
        else {
            p.isStroke = true;
            p.strokeWidth = strokeWidth;
        }
        return p;
    };
}
