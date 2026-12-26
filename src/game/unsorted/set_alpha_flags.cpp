/* armcc 5.04 b82 matched TU. */
/* FUN_00191df4: sets the float at +0x44 (an alpha, by the 1.0 test) when it changes, marks bit 26 of the word at +0x48
 * and sets bit 26 of the word at +0x4C only when the new value is 1.0. 0x5F7F7C is a byte look-alike. Called from
 * 0x16897C. A widget place's alpha.
 * Written from the game's code; no assert string names the file. */
#include "grezzo/class_0063c814.h"

extern "C" {

void FUN_00191df4(UiWidgetPlace* place, f32 alpha) {
    if (place->alpha != alpha) {
        place->alpha = alpha;
        place->flags |= UI_WIDGET_ALPHA_CHANGED;
        place->activeFlags &= ~UI_WIDGET_ALPHA_CHANGED;
        if (alpha == 1.0f) {
            place->activeFlags |= UI_WIDGET_ALPHA_CHANGED;
        }
    }
}
}
