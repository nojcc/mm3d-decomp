/* armcc 5.04 b82 matched TU. */
/* FUN_0059b2ec (0x59B2EC): gives the state to the icon of the button it is given, and for the button at +0x60 sets the
 * frame of the animation at +0xB8. In its own file so that the calls to it in class_00639e64.cpp stay calls. No assert
 * string names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_00639e64.h"

void FUN_0059b2ec(Unk639E64* self, UiStateLayout* button, s32 arg2) {
    if (button == self->unk_68) {
        FUN_00601c34(self->unk_7C, arg2);
    } else if (button == self->unk_4C) {
        FUN_00601c34(self->unk_74, arg2);
    } else if (button == self->unk_48) {
        FUN_00601c34(self->unk_70, arg2);
    } else if (button == self->unk_44) {
        FUN_00601c34(self->unk_6C, arg2);
    } else if (button == self->unk_50) {
        FUN_00601c34(self->unk_78, arg2);
    } else if (button == self->unk_60) {
        UiAnimPlayer_SetFrame(self->unk_B8, (arg2 == 1) ? 1.0f : 0.0f);
    }
}
