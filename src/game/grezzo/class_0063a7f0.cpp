/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63A7F0 (include/grezzo/class_0063a7f0.h). No assert string names the file, so the name is a
 * placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063a7f0.h"

void Unk63A7F0::vfunc_00(s32 event) {
    if (event == 1) {
        Unk10FE30* owner = this->owner;
        UiAnim* anim = UiLayout_FindAnim(owner->message, "close");

        UiAnimPlayer_Play(UiLayout_FindPlayer(owner->message, D_0011DBEC), anim, 0, 0.0f);
    }
}
