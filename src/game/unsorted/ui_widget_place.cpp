/* armcc 5.04 b82 matched TU. */
/* FUN_001511c4 (0x1511C4): sets a widget place's translate.y, marks it set in flags, and keeps
 * UI_WIDGET_TRANSLATE_Y in activeFlags only while it is the default, 0 (z3Dlayout.h). Written from the game's code: no
 * zeldaret counterpart. The game has a second copy of its code, so it keeps its address for a name; no assert string
 * names the file, so the file's name is a placeholder. */
#include "global.h"

extern "C" {

void FUN_001511c4(UiWidgetPlace* place, f32 y) {
    if (place->translate.y != y) {
        place->translate.y = y;
        place->flags |= UI_WIDGET_TRANSLATE_Y;
        place->activeFlags &= ~UI_WIDGET_TRANSLATE_Y;
        if (y == 0.0f) {
            place->activeFlags |= UI_WIDGET_TRANSLATE_Y;
        }
    }
}
}
