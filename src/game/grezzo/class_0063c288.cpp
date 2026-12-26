/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C288. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c288.h"
#include "grezzo/layout_names.h"

Unk63C288::Unk63C288() {
    ready = false;
    players[0] = NULL;
    players[1] = NULL;
}

Unk63C288::~Unk63C288() {
}

// The names are externs because the game keeps them in another order than the table (include/grezzo/layout_names.h).
void Unk63C288::vfunc_1C(void* arg) {
    const char* playerNames[] = { D_0063EA24, D_00649A94 };
    const char* animNames[] = { D_00640C78, D_00640C88 };
    u32 i;

    Unk63C814::vfunc_1C(arg);
    for (i = 0; i < 2; i++) {
        players[i] = UiLayout_FindPlayer(this, playerNames[i]);
        UiAnimPlayer_SetAnim(players[i], UiLayout_FindAnim(this, animNames[i]));
        ((UiAnimPlayer*)players[i])->speed = 0.0f;
    }
    unk_17C[0] = ((UiAnimPlayer*)players[0])->anim;
    unk_17C[1] = UiLayout_FindAnim(this, "number01_ani");
    unk_17C[2] = UiLayout_FindAnim(this, "hint_num");
    ready = true;
}
