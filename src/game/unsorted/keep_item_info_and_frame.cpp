/* armcc 5.04 b82. FUN_001695b8 is NON_MATCHING: see the comment on it. */
/* FUN_001695b8 (0x1695B8): keeps the item and shows its frame of the icon animation. Written from the game's code. */
#include "global.h"

typedef struct Unk1695B8Info {
    /* 0x0 */ s32 item;
    /* 0x4 */ s32 unk_4;
    /* 0x8 */ s32 unk_8;
} Unk1695B8Info;

typedef struct Unk1695B8 {
    /* 0x000 */ char unk_000[0x170];
    /* 0x170 */ void* player;
    /* 0x174 */ Unk1695B8Info info;
    /* 0x180 */ s32 unk_180;
} Unk1695B8;

extern "C" {

#ifdef NON_MATCHING
// About 11 words off. It matches with the frame set in a helper that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void FUN_001695b8(Unk1695B8* self, s32 arg1, const Unk1695B8Info* info) {
    self->unk_180 = arg1;
    self->info = *info;
    UiAnimPlayer_SetAnim(self->player, UiLayout_FindAnim(self, D_0017EA50));
    f32 frame = (s32)D_0061ED78[info->item];

    UiAnimPlayer_SetFrame(self->player, frame);
}
#endif
}
