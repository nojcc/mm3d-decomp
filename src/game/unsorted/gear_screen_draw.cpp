/* armcc 5.04 b82 matched TU. */
/* GearScreen_Draw (0x5A604C): GearScreen_Draw: dims the top screen and queues its layouts. Written from the game's
 * code. */
#include "global.h"
#include "z3Dui.h"
#include "grezzo/class_0063a0dc.h"
#include "grezzo/class_0063a708.h"

extern "C" {

void GearScreen_Draw(GearScreen* self) {
    Color_RGBAf color;

    color.r = 0.0f;
    color.g = 0.0f;
    color.b = 0.0f;
    color.a = 0.5f;

    func_00179AE8(FUN_00175a88(), 2, &color, 0);
    if (self->picture != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->picture, 2, 0);
    }
    if (self->titleBar != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->titleBar, 2, 0);
    }
    if (self->touchBackground != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->touchBackground, 4, 0);
    }
    if (self->page != NULL) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->page, 5, 0);
    }
    if (self->cursorShown) {
        LayoutDrawManager_Draw(LayoutDrawManager_Get(), self->cursor, 5, 0);
    }
}
}
