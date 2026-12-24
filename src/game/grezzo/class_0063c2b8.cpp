/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C2B8. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor and slot 11 (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c2b8.h"

void Unk63C2B8::vfunc_28(s32 index, s32 arg) {
    UiWidget_SetMessage(this, slots[index], arg, 9, 1, 0, 0);
}

#ifdef NON_MATCHING
// 5 words off. The game copies the two name pointers to the stack with ldm/stm; armcc copies them
// with ldrd/strd.
void Unk63C2B8::vfunc_1C() {
    const char* names[] = { "e_quest_title_pane", "e_quest_num_pane" };

    Unk63C814::vfunc_1C();
    for (s32 i = 0; i < 2; i++) {
        slots[i] = UiLayout_FindWidget(this, names[i]);
    }
}
#endif

void Unk63C2B8::vfunc_0C() {
    Unk63C814::vfunc_0C();
}

Unk63C2B8::Unk63C2B8() {
    unk_178 = 0xFF;
}

Unk63C2B8::~Unk63C2B8() {
    vfunc_0C();
}

void Unk63C2B8::vfunc_20() {
}
