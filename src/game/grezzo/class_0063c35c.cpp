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

#ifdef NON_MATCHING
// 6 words off. The game puts the two strings' addresses in r5 and r6 before the base call; armcc
// builds each one where it is passed.
void Unk63C35C::vfunc_1C() {
    Unk63C814::vfunc_1C();
    player = UiLayout_FindPlayer(this, "main");
    anim = UiLayout_FindAnim(this, "dim_anim");
    unk_171 = true;
    unk_170 = true;
}
#endif
