/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C35C. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor and slot 3 (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c35c.h"

Unk63C35C::Unk63C35C() {
    unk_170 = 0;
    unk_171 = 0;
    player = NULL;
    anim = NULL;
}

Unk63C35C::~Unk63C35C() {
}

void Unk63C35C::vfunc_1C(void* arg) {
    const char* playerName = "main";
    const char* animName = "dim_anim";

    Unk63C814::vfunc_1C(arg);
    player = UiLayout_FindPlayer(this, playerName);
    anim = UiLayout_FindAnim(this, animName);
    unk_171 = true;
    unk_170 = true;
}
