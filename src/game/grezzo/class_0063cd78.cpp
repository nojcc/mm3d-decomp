/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63CD78. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor, slot 3 and slots 11 to 14 (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063cd78.h"

Unk63CD78::~Unk63CD78() {
}

// Plays anim index, or stops the player when it has none.
void Unk63CD78::vfunc_28(s32 index) {
    if (enabled) {
        if (anims[index] != NULL) {
            UiAnimPlayer_SetAnim(player, anims[index]);
        } else {
            UiAnimPlayer_Play(player, NULL, 0, 0.0f);
        }
        current = index;
    }
}
