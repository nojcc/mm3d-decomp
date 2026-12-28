/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C974. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv).
 * FUN_0017e974 (0x17E974) shows a message in one of its two texts, by the message's range. */
#include "grezzo/class_0063c974.h"
#include "grezzo/class_0063cef8.h"

void Unk63C974::vfunc_0C() {
    Unk63C814::vfunc_0C();
}

Unk63C974::~Unk63C974() {
}

void FUN_0017e974(Unk63C974* self, s32 textId) {
    s32 alignment = TEXT_ALIGN_CENTRE;

    self->timer = 0;
    if (textId >= 0x100 && textId <= 0x1FF) {
        alignment = TEXT_ALIGN_LEFT;
        self->index = 0;
    } else if (textId >= 0x1BB2 && textId <= 0x1BFF) {
        self->index = 1;
    }
    UiAnimPlayer_Play(self->player, self->anims[self->index * 2], 0, 0.0f);
    self->texts[self->index]->style.alignment = alignment;
    FUN_001b83b8(self->texts[self->index], textId, -1, 0);
    self->timer = 60;
    self->unk_18C = 1;
}

#ifdef NON_MATCHING
// The code matches, but armcc's symbol is 140 bytes: it keeps the two array addresses after "main" in the
// symbol, while the function table's code column for 0x5FEFE4 is 132 and leaves them out.
void Unk63C974::vfunc_1C(void* arg) {
    s32 i;

    player = (UiAnimPlayer*)UiLayout_FindPlayer(this, "main");
    for (i = 0; i < 4; i++) {
        anims[i] = UiLayout_FindAnim(this, D_00656480[i]);
    }
    for (i = 0; i < 2; i++) {
        texts[i] = (TextElement*)((Unk63C974Pane*)UiLayout_FindWidget(this, D_00656490[i]))->unk_28;
    }
    unk_18C = 0;
    timer = 0;
    index = 0;
}
#endif
