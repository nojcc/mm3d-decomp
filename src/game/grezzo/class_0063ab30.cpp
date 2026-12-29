/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63AB30. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file
 * emits the vtable; --vfe removed the deleting destructor (symbols/vtable_zeros.csv). Slot 3 and the
 * destructor put the fields back as the constructor sets them. The constructor stores layoutClass before
 * it builds the root widget, so layoutClass is in its initialiser list. */
#include "grezzo/class_0063ab30.h"

UiLayout::UiLayout() : layoutClass(NULL) {
    unk_144 = NULL;
    unk_148 = 0;
    players = NULL;
    playerCount = 0;
    entries = NULL;
    entryCount = 0;
    unk_15C = NULL;
    unk_160 = 0;
    unk_164 = 1;
    unk_168 = NULL;
}

void UiLayout::vfunc_0C() {
    layoutClass = NULL;
    unk_144 = NULL;
    unk_148 = 0;
    players = NULL;
    playerCount = 0;
    entries = NULL;
    entryCount = 0;
    unk_15C = NULL;
    unk_160 = 0;
    unk_164 = 1;
    unk_168 = NULL;
    root.vfunc_10();
}

UiLayout::~UiLayout() {
    vfunc_0C();
}

extern "C" void UiLayout_Calc(UiLayout* layout, f32 step) {
    layout->vfunc_10((void*)&UiLayout_IdentityMtx(), D_0061D7E4, (void*)&Matrix2x3::Identity(), step, 7);
}

#ifdef NON_MATCHING
// 19 words off. extra is an integer passed on the stack (UiLayout_Calc passes 7); the game keeps it in s17 across the
// calls and stores it with vstr, armcc in fp. compiler: int-vfp.
void UiLayout::vfunc_10(void* a, void* b, void* c, f32 speed, s32 extra) {
    s32 i;

    FUN_001caaf4(&root);
    if (unk_164 != 0) {
        unk_164 = 0;
        speed = 0.0f;
    }
    for (i = 0; i < playerCount; i++) {
        UiAnimPlayer* player = players[i];

        if (player != NULL) {
            player->unk_0A = 0;
            FUN_00179e7c(player, speed);
            FUN_0017ffd4(player, this);
        }
    }
    FUN_00179f00(&root, a, b, c, speed, extra);
}
#endif
