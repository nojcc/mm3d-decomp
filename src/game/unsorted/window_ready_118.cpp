/* FUN_001d8730 (0x1D8730): whether a text has its second texture and its byte at +0x118
 * set, and the global byte D_00656554 is set (MessageWindow_SetText and 0x1D1998 call it). Written from the game's
 * code: no zeldaret counterpart. */
#include "global.h"

extern "C" u8 D_00656554;

extern "C" bool FUN_001d8730(TextElement* self) {
    if ((self->style.texture2 != NULL) && self->style.unk_F0[0] && D_00656554) {
        return true;
    }
    return false;
}
