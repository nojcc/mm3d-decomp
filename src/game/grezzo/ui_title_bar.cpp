/* armcc 5.04 b82 matched TU. */
/* Title bar layouts (UiTitleBarLayout, include/grezzo/ui_layouts.h). No assert string names the file, so the name is a
 * placeholder. No zeldaret counterpart. */
#include "grezzo/ui_layouts.h"

extern "C" {

void FUN_00133acc(UiLayout* layout, s32 frame) {
    UiTitleBarLayout* self = (UiTitleBarLayout*)layout;

    UiAnimPlayer_SetFrame(self->framePlayer, frame);
}

void FUN_00133adc(UiLayout* layout) {
    UiTitleBarLayout* self = (UiTitleBarLayout*)layout;

    UiAnimPlayer_Play(self->player, self->inAnim, 0, 0.0f);
}

void FUN_00133b0c(UiLayout* layout) {
    UiTitleBarLayout* self = (UiTitleBarLayout*)layout;

    UiAnimPlayer_Play(self->player, self->outAnim, 0, 0.0f);
}
}
