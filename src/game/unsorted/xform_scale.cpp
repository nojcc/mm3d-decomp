/* armcc 5.04 b82 matched TU. */
/* FUN_001dc9bc (0x1DC9BC): sets a widget's place when it changes, marks its three bits (0x700) dirty and records which
 * axes are zero. Called from 0x1DA244 and the code at 0x5BFDD0. FUN_005c4d5c (0x5C4D5C) does the same for x alone.
 * Written from the game's code: no zeldaret counterpart. No assert string names the file, so the names are
 * placeholders. */
#include "global.h"
#include "z3Dlayout.h"

extern "C" {

void FUN_001dc9bc(UiWidgetPlace* place, Vec3f* translate) {
    if ((place->translate.x != translate->x) || (place->translate.y != translate->y) ||
        (place->translate.z != translate->z)) {
        place->translate = *translate;
        place->flags |= UI_WIDGET_TRANSLATE_X | UI_WIDGET_TRANSLATE_Y | UI_WIDGET_TRANSLATE_Z;
        place->activeFlags &= ~(UI_WIDGET_TRANSLATE_X | UI_WIDGET_TRANSLATE_Y | UI_WIDGET_TRANSLATE_Z);
        if (translate->x == 0.0f) {
            place->activeFlags |= UI_WIDGET_TRANSLATE_X;
        }
        if (translate->y == 0.0f) {
            place->activeFlags |= UI_WIDGET_TRANSLATE_Y;
        }
        if (translate->z == 0.0f) {
            place->activeFlags |= UI_WIDGET_TRANSLATE_Z;
        }
    }
}

void FUN_005c4d5c(UiWidgetPlace* place, f32 x) {
    if (place->translate.x != x) {
        place->translate.x = x;
        place->flags |= UI_WIDGET_TRANSLATE_X;
        place->activeFlags &= ~UI_WIDGET_TRANSLATE_X;
        if (x == 0.0f) {
            place->activeFlags |= UI_WIDGET_TRANSLATE_X;
        }
    }
}
}
