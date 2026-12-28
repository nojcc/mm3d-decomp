/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63CD18. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063cd18.h"
#include "grezzo/layout_names.h"

Unk63CD18::~Unk63CD18() {
}

// The names are externs because the game keeps them in another order than the table (include/grezzo/layout_names.h).
void Unk63CD18::vfunc_1C(void* arg) {
    const char* names[] = { D_0063EA24, D_0063F2E4, D_0063F2D4 };

    FUN_005fd7c0(this, names, players, 3);
    anims[0] = UiLayout_FindAnim(this, "show");
    anims[3] = UiLayout_FindAnim(this, "button_icon");
    anims[1] = UiLayout_FindAnim(this, "example");
    anims[2] = UiLayout_FindAnim(this, "example_to_show");
    anims[4] = UiLayout_FindAnim(this, "switch_note_icon");
    anims[5] = UiLayout_FindAnim(this, "success");
    Unk63C814::vfunc_1C(arg);
    unk_194 = 0;
}

void FUN_006025bc(Unk63CD18* self) {
    UiAnimPlayer_Play(self->players[2], self->anims[1], 0, 0.0f);
}

void FUN_0060264c(Unk63CD18* self, u8 note) {
    FUN_00191e88(self->players[1], self->anims[3], note);
    self->unk_194 = note;
}

void FUN_0060276c(Unk63CD18* self, u8 note) {
    FUN_00191e88(self->players[1], self->anims[4], note);
    self->unk_194 = note;
}
