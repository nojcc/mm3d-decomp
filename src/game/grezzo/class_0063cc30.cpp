/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63CC30. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor and slot 3 (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063cc30.h"

Unk63CC30::Unk63CC30() {
    ready = false;
    unk_174 = 0;
    unk_178 = 0;
    unk_17C = NULL;
    player = NULL;
    unk_1C8 = NULL;
}

Unk63CC30::~Unk63CC30() {
}

#ifdef NON_MATCHING
// The game keeps r4 pushed before the early return and has a `cmp r1, #0` on anims[index] before the call
// that nothing reads; armcc returns at once and has no compare.
bool Unk63CC30::FUN_00601c70(s32 index) {
    if (!ready) {
        return false;
    }
    UiAnimPlayer_Play(player, anims[index], 0, 0.0f);
    return true;
}
#endif

void Unk63CC30::FUN_00601cac() {
    if (ready) {
        UiAnimPlayer_Play(player2, anim, 0, 0.0f);
    }
}
