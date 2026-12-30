/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Giant/z_en_giant.c.
 * EnGiant_ChangeAnim. `this` is `self`. MM3D's:
 * - there are 35 animations, where mm has 15, and sAnimations (0x676DB0) holds their numbers (0x4C633C, 0x4C6350);
 * - 26 to walking has no 10 frame morph (0x4C63BC), and changing to or from 29 has one, but not 30 to 29 (0x4C6378 to
 *   0x4C6418);
 * - idle to 26 or 30 morphs over 3 frames (0x4C641C), and 28 to 21, 27 to struggling and struggling to 23 over -2
 *   (0x4C63A0, 0x4C6464, 0x4C6470);
 * - 19 of the 35, two of which share a number, then play at 1.5 speed with unk_89 set (0x4C6484 to 0x4C6540). */
#include "game/actors/En_Giant/z_en_giant.h"

extern "C" {

static s32 sAnimations[] = {
    1,  2,  9,  10, 11, 12, 13, 14, 15, 3,  4,  5,  6,  7,  8,  17, 17, 18,
    19, 20, 21, 22, 23, 24, 25, 26, 16, 27, 28, 30, 29, 31, 32, 33, 34,
};

void EnGiant_ChangeAnim(EnGiant* self, s16 animIndex) {
    if ((animIndex >= GIANT_ANIM_LOOK_UP_START) && (animIndex < ARRAY_COUNT(sAnimations))) {
        if (((self->animIndex == GIANT_ANIM_WALKING_LOOP) && (animIndex != GIANT_ANIM_WALKING_LOOP)) ||
            ((animIndex == GIANT_ANIM_WALKING_LOOP) && (self->animIndex != GIANT_ANIM_WALKING_LOOP) &&
             (self->animIndex != 26)) ||
            ((self->animIndex == 29) && (animIndex != 29)) ||
            ((animIndex == 29) && (self->animIndex != 29) && (self->animIndex != 30))) {
            FUN_0046bf8c(&self->skelAnime, sAnimations[animIndex], 1.0f, 0.0f,
                         FUN_00240c08(&self->skelAnime, sAnimations[animIndex]), ANIMMODE_ONCE, 10.0f);
        } else if ((self->animIndex == GIANT_ANIM_IDLE_LOOP) && ((animIndex == 26) || (animIndex == 30))) {
            FUN_0046bf8c(&self->skelAnime, sAnimations[animIndex], 1.0f, 0.0f,
                         FUN_00240c08(&self->skelAnime, sAnimations[animIndex]), ANIMMODE_ONCE, 3.0f);
        } else if (((self->animIndex == 28) && (animIndex == 21)) ||
                   ((self->animIndex == 27) && (animIndex == GIANT_ANIM_STRUGGLE_START)) ||
                   ((self->animIndex == GIANT_ANIM_STRUGGLE_START) && (animIndex == 23))) {
            FUN_0046bf8c(&self->skelAnime, sAnimations[animIndex], 1.0f, 0.0f,
                         FUN_00240c08(&self->skelAnime, sAnimations[animIndex]), ANIMMODE_ONCE, -2.0f);
        } else {
            FUN_0050f550(&self->skelAnime, sAnimations[animIndex]);
        }

        if ((sAnimations[animIndex] == 12) || (sAnimations[animIndex] == 13) || (sAnimations[animIndex] == 18) ||
            (sAnimations[animIndex] == 19) || (sAnimations[animIndex] == 20) || (sAnimations[animIndex] == 21) ||
            (sAnimations[animIndex] == 23) || (sAnimations[animIndex] == 24) || (sAnimations[animIndex] == 25) ||
            (sAnimations[animIndex] == 26) || (sAnimations[animIndex] == 17) || (sAnimations[animIndex] == 27) ||
            (sAnimations[animIndex] == 28) || (sAnimations[animIndex] == 31) || (sAnimations[animIndex] == 32) ||
            (sAnimations[animIndex] == 33) || (sAnimations[animIndex] == 34) || (sAnimations[animIndex] == 15)) {
            self->skelAnime.unk_3C.playSpeed = 1.5f;
            SkelAnime_SetUnk89(&self->skelAnime, 1);
        }
        self->animIndex = animIndex;
    }
}
}
