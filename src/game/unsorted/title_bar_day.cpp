/* armcc 5.04 b82 matched TU. */
/* UiTitleBar_SetDay (0x192974): sets the frame of the player at +0x174 to a day. Written from the game's code. */
#include "grezzo/ui_layouts.h"

extern "C" {

void UiTitleBar_SetDay(UiTitleBarLayout* self, s32 day) {
    UiAnimPlayer_SetFrame(self->dayPlayer, day);
}
}
