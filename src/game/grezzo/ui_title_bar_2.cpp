/* armcc 5.04 b82 matched TU. */
/* Two title bar functions (UiTitleBarLayout, include/grezzo/ui_layouts.h) armlink placed apart from the others. No
 * assert string names the file, so the name is a placeholder. No zeldaret counterpart. */
#include "grezzo/ui_layouts.h"

extern "C" {

s8 FUN_005f8934(UiLayout* layout) {
    UiTitleBarLayout* self = (UiTitleBarLayout*)layout;

    return self->player->playing;
}

void FUN_005f8940(UiLayout* layout) {
    UiTitleBarLayout* self = (UiTitleBarLayout*)layout;

    UiAnimPlayer_Play(self->player, NULL, 0, 0.0f);
}
}
