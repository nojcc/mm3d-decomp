/* armcc 5.04 b82 matched TU. */
/* FUN_005f27c8 (0x5F27C8): shows or hides the widget icon_fairy_comp, and sets no animation when it is shown. Written
 * from the game's code. */
#include "global.h"
#include "grezzo/class_0063c814.h"
#include "grezzo/ui_layouts.h"

typedef struct Unk5F27C8 {
    /* 0x000 */ char unk_000[0x238];
    /* 0x238 */ void* player;
} Unk5F27C8;

extern "C" {

void FUN_005f27c8(Unk5F27C8* self, bool visible) {
    UiWidget* widget = (UiWidget*)UiLayout_FindWidget(self, "icon_fairy_comp");

    UiWidget_SetVisible(&widget->place, visible);
    if (visible) {
        UiAnimPlayer_SetAnim(self->player, NULL);
    }
}
}
