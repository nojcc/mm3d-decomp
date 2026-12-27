/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C4A4. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063c4a4.h"
#include "grezzo/layout_names.h"

#ifdef NON_MATCHING
// About 3 words off. It matches with c set in every branch in place of once at the top, which is steering
// (CONTRIBUTING section 6).
void Unk63C4A4::vfunc_28(s32 index, s32 arg) {
    s32 a = 0;
    s32 c = 0;

    if (index == 3) {
        a = -1;
    } else if (index == 5) {
        c = 1;
    }
    UiWidget_SetMessage(this, slots[index], arg, 9, a, 1, c);
}
#endif

void Unk63C4A4::vfunc_20() {
}

void Unk63C4A4::vfunc_0C() {
    Unk63C814::vfunc_0C();
}

Unk63C4A4::Unk63C4A4() {
    slots[0] = NULL;
    slots[1] = NULL;
    slots[2] = NULL;
    slots[3] = NULL;
    slots[4] = NULL;
    slots[5] = NULL;
}

Unk63C4A4::~Unk63C4A4() {
    vfunc_0C();
}

// The names are externs because the game keeps them in another order than the table (include/grezzo/layout_names.h).
void Unk63C4A4::vfunc_1C(void* arg) {
    s32 i;
    const char* names[] = { D_00640144, D_00640134, D_0064011C, D_00640128, D_00640154, D_0064015C };

    Unk63C814::vfunc_1C(arg);
    for (i = 0; i < 6; i++) {
        slots[i] = UiLayout_FindWidget(this, names[i]);
    }
    pictogram = UiLayout_FindWidget(this, "pictogram");
    detail = UiLayout_FindWidget(this, "quest_list_detail");
}
