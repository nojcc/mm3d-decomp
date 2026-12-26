/* armcc 5.04 b82 matched TU. */
/* UiTitleBar_SetTime (0x125D54): shows a time of day on the title bar. Written from the game's code. */
#include "grezzo/ui_layouts.h"

extern "C" {

void UiTitleBar_SetTime(void* self, u16 time) {
    s32 hour = time * (24.0f / 0x10000);
    s32 minute = (u16)(time - hour * (0x10000 / 24.0f)) * (60.0f * 24.0f / 0x10000);

    FUN_00133b24(self, hour, minute);
}
}
