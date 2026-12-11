/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Knight/z_en_knight.c.
 * EnKnight_SetupWait in its own unit: z_en_knight.cpp calls it, and defining it there would inline it.
 * unk_10C4 selects the idle animation (index 8, otherwise 63). The wait is mm's 20 to 70 frames times 1.5,
 * rounded, for 30 frames a second. */
#include "game/actors/En_Knight/z_en_knight.h"

extern "C" {

void EnKnight_SetupWait(EnKnight* self, PlayState* play) {
    AnimationHeader* anim = KNIGHT_ANIM_IDLE;

    if (self->unk_10C4) {
        anim = KNIGHT_ANIM_IDLE_10C4;
    }
    Animation_MorphToLoop(&self->skelAnime, anim, -5.0f);
    self->actionFunc = EnKnight_Wait;
    self->timers[0] = (Rand_ZeroFloat(50.0f) + 20.0f) * 3.0f / 2.0f + 0.5f;
}
}
