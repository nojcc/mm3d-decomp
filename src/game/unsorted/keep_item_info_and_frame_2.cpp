/* armcc 5.04 b82 matched TU. */
/* FUN_0015a044 (0x15A044): gives the widget and the item to the first free one of the 24 item icon layouts and returns
 * it. index is a byte in the game (0x15A068). Written from the game's code: no zeldaret counterpart. */
#include "global.h"
#include "unk_1695b8.h"

extern "C" {

Unk1695B8* FUN_0015a044(UiWidget* widget, const Unk1695B8Info* info) {
    if (widget == NULL) {
        return NULL;
    }
    for (s32 i = 0; i < 24; i++) {
        u8 index = i + 24;
        Unk1695B8* icon = (Unk1695B8*)UiCommonLayouts::Get().GetLayout(index);

        if (icon->unk_180 == NULL) {
            FUN_001695b8(icon, widget, info);
            return icon;
        }
    }
    return NULL;
}
}
