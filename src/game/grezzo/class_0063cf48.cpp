/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63CF48. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063cf48.h"
#include "grezzo/class_0063c138.h"
#include "grezzo/layout_names.h"

Unk63CF48::~Unk63CF48() {
}

// Plays "loading" from the player "main". The game keeps both names in .data, where C would not put a literal.
void Unk63CF48::vfunc_1C(void* arg) {
    UiAnimPlayer* player;
    UiAnim* anim;

    Unk63C814::vfunc_1C(arg);
    player = UiLayout_FindPlayer(this, D_006B0B39);
    anim = FUN_00169cfc(layoutClass, D_006B0B3E);
    UiAnimPlayer_Play(player, anim, 1, 0.0f);
}
