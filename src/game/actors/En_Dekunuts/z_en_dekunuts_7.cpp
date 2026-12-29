/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dekunuts/z_en_dekunuts.c.
 * func_808BD870, in its own unit so the statics in z_en_dekunuts.cpp stay inlined. `this` is `self`.
 * The idle animation is index 8. Coming from the spit sets unk_190 to 0x1003 (mm's 4098). */
#include "game/actors/En_Dekunuts/z_en_dekunuts.h"

extern "C" {

void func_808BD870(EnDekunuts* self) {
    Animation_MorphToLoop(&self->skelAnime, DEKU_SCRUB_ANIM_IDLE, -3.0f);
    if (self->actionFunc == func_808BDA4C) {
        self->unk_190 = 0x1003;
    } else {
        self->unk_190 = 1;
    }
    self->actionFunc = func_808BD8D8;
}

#ifdef NON_MATCHING
// 14 words off: the game sets the flag after it compares the play speed (0x2A6850, 0x2A685C) and keeps it in r7; mm's
// `phi_v1 = false` comes before the read and gives r6. Written as the compare itself it matches, but nothing shows
// that. MM3D's: the height goes through s16 (0x2A6934), and unk_190 is 3 where mm's is 2 (0x2A6A00).
static void func_808BD78C(EnDekunuts* self) {
    FUN_00512ba4(&self->skelAnime, DEKU_SCRUB_ANIM_LOOK_AROUND);
    self->unk_190 = 3;
    self->actionFunc = func_808BD7D4;
}

static void func_808BE680(EnDekunuts* self) {
    Animation_MorphToLoop(&self->skelAnime, DEKU_SCRUB_ANIM_IDLE, -3.0f);
    self->actionFunc = func_808BE6C4;
}

void func_808BD49C(EnDekunuts* self, PlayState* play) {
    s32 phi_v1 = false;

    if (SkelAnime_GetPlaySpeed(&self->skelAnime) < 0.5f) {
        phi_v1 = true;
    }

    if (phi_v1 && (self->unk_190 != 0)) {
        self->unk_190--;
    }

    if (FUN_004cfac0(&self->skelAnime, 9.0f, 2.0f / 3)) {
        self->collider.base.acFlags |= AC_ON;
    } else if (FUN_004cfac0(&self->skelAnime, 8.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_UP);
    }

    self->collider.dim.height = (s16)((s32)((CLAMP(FUN_004ab850(&self->skelAnime), 9.0f, 12.0f) - 9.0f) * 9.0f) + 5);

    if (!phi_v1 && (self->actor.params == ENDEKUNUTS_GET_FF00_0) && (Player_GetMask(play) != PLAYER_MASK_STONE) &&
        (self->actor.xzDistToPlayer < 120.0f)) {
        func_808BDC9C(self);
    } else if (FUN_004cfab0(&self->skelAnime)) {
        if (((self->unk_190 == 0) && (self->actor.xzDistToPlayer > 320.0f)) ||
            (Player_GetMask(play) == PLAYER_MASK_STONE)) {
            func_808BD78C(self);
        } else {
            if (self->actor.params == ENDEKUNUTS_GET_FF00_1) {
                func_808BE680(self);
            } else if ((self->actor.params == ENDEKUNUTS_GET_FF00_0) && (self->actor.xzDistToPlayer < 120.0f)) {
                func_808BDC9C(self);
            } else {
                func_808BD870(self);
            }
        }
    }

    if (phi_v1 && ((self->actor.xzDistToPlayer > 160.0f) || (self->actor.params != ENDEKUNUTS_GET_FF00_0)) &&
        (((self->actor.params == ENDEKUNUTS_GET_FF00_0) && (fabsf(self->actor.playerHeightRel) < 120.0f)) ||
         ((self->actor.params == ENDEKUNUTS_GET_FF00_2) && (self->actor.playerHeightRel > -60.0f)) ||
         (self->actor.params == ENDEKUNUTS_GET_FF00_1)) &&
        ((self->unk_190 == 0) || (self->actor.xzDistToPlayer < 480.0f))) {
        FUN_004f7144(&self->skelAnime, 1.0f);
    }
}
#endif
}
