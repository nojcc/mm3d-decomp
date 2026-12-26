/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C644. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor and slot 3 (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c644.h"

Unk63C644::Unk63C644() {
    ready = false;
    player = NULL;
}

Unk63C644::~Unk63C644() {
}

void Unk63C644::vfunc_1C(void* arg) {
    const char* playerNames[] = { "char_seal_blink_anim_player" };
    const char* animName = "char_seal_blink_anim";

    Unk63C814::vfunc_1C(arg);
    player = UiLayout_FindPlayer(this, playerNames[0]);
    UiAnimPlayer_Play(player, UiLayout_FindAnim(this, animName), 0, 0.0f);
    FUN_0019294c(player);
    ready = true;
}
