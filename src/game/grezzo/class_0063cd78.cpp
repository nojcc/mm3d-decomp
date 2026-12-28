/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63CD78. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is defined here, so this file emits the
 * vtable; --vfe removed the deleting destructor, slot 3 and slots 11 to 14 (symbols/vtable_zeros.csv). */
#include "grezzo/class_0063cd78.h"
#include "grezzo/layout_names.h"

Unk63CD78::Unk63CD78() {
    player = NULL;
}

Unk63CD78::~Unk63CD78() {
}

// Plays anim index, or stops the player when it has none.
void Unk63CD78::vfunc_28(s32 index) {
    if (enabled) {
        if (anims[index] != NULL) {
            UiAnimPlayer_SetAnim(player, anims[index]);
        } else {
            UiAnimPlayer_Play(player, NULL, 0, 0.0f);
        }
        current = index;
    }
}

// The names are externs because the game keeps them in another order than the table (include/grezzo/layout_names.h).
#ifdef NON_MATCHING
// 13 words off. It matches with the root taken through a getter that nothing shows the game has, which is
// steering (CONTRIBUTING section 6).
void Unk63CD78::vfunc_1C(void* arg) {
    s32 i;

    Unk63CAA0::Unk63C814::vfunc_1C(arg);
    const char* names[] = { D_0063EFB0, D_0063EF9C, D_0063EFA4, D_0063EF90 };
    for (i = 0; i < 4; i++) {
        panes[i] = &root;
        anims[i] = UiLayout_FindAnim(this, names[i]);
    }
    player = UiLayout_FindPlayer(this, "main");
    if (player != NULL) {
        UiAnimPlayer_SetFrame(player, 0.0f);
        ((UiAnimPlayer*)player)->speed = 0.0f;
    }
    enabled = true;
    for (i = 0; i < 4; i++) {
        FUN_00600c78(i, "chr_frame_pane");
        FUN_0060101c(i, "chr_frame_pane");
    }
    vfunc_28(current);
}
#endif
