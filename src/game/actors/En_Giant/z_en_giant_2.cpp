/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Giant/z_en_giant.c.
 * EnGiant_PlaySound. `this` is `self`, and Animation_OnFrame is FUN_004cfac0 with a step of 2/3. MM3D's: the walk's
 * frames are 54 and 143 (0x26DB60, 0x26DB7C; mm 40 and 100), and three animations mm does not have make the footstep
 * sound too: 26 on frame 35 (0x26DBD4), 29 on 45 and 120 (0x26DB48, 0x26DBB4) and 30 on 45 (0x26DB48), all picked by
 * one switch (0x26DB34 to 0x26DB54). Falling over plays mm's sound on frame 30
 * (0x26DC24; mm 40), and sound 0x1000453, whose name isn't known, on frame 40 (0x26DC4C). sfxId is a word, compared
 * with -1 (0x26DC7C). Both reads of curFrame go through a reference to skelAnime's object, whose address the game holds
 * (0x26DC78, read at 0x26DC9C and 0x26DCD8). */
#include "game/actors/En_Giant/z_en_giant.h"

extern "C" {

void EnGiant_PlaySound(EnGiant* self) {
    if ((self->actor.draw != NULL) && (self->alpha > 0)) {
        switch (self->animIndex) {
            case GIANT_ANIM_WALKING_LOOP:
                if (FUN_004cfac0(&self->skelAnime, 54.0f, 2.0f / 3.0f) ||
                    FUN_004cfac0(&self->skelAnime, 143.0f, 2.0f / 3.0f)) {
                    Actor_PlaySfx(&self->actor, NA_SE_EV_KYOJIN_WALK);
                }
                break;

            case 29:
                if (FUN_004cfac0(&self->skelAnime, 45.0f, 2.0f / 3.0f) ||
                    FUN_004cfac0(&self->skelAnime, 120.0f, 2.0f / 3.0f)) {
                    Actor_PlaySfx(&self->actor, NA_SE_EV_KYOJIN_WALK);
                }
                break;

            case 26:
                if (FUN_004cfac0(&self->skelAnime, 35.0f, 2.0f / 3.0f)) {
                    Actor_PlaySfx(&self->actor, NA_SE_EV_KYOJIN_WALK);
                }
                break;

            case 30:
                if (FUN_004cfac0(&self->skelAnime, 45.0f, 2.0f / 3.0f)) {
                    Actor_PlaySfx(&self->actor, NA_SE_EV_KYOJIN_WALK);
                }
                break;

            default:
                break;
        }

        if (self->animIndex == GIANT_ANIM_FALLING_OVER) {
            if (FUN_004cfac0(&self->skelAnime, 30.0f, 2.0f / 3.0f)) {
                Actor_PlaySfx(&self->actor, NA_SE_EV_KYOJIN_VOICE_FAIL);
            }
            if (FUN_004cfac0(&self->skelAnime, 40.0f, 2.0f / 3.0f)) {
                Actor_PlaySfx(&self->actor, 0x1000453);
            }
        }

        SkelAnimeUnk3C& anim = self->skelAnime.unk_3C;
        if ((self->sfxId != 0xFFFFFFFF) &&
            (((self->animIndex == GIANT_ANIM_BIG_CALL_START) && (anim.curFrame >= 18.0f)) ||
             (self->animIndex == GIANT_ANIM_BIG_CALL_LOOP))) {
            Actor_PlaySfx_Flagged(&self->actor, self->sfxId);
        }

        if (((self->animIndex == GIANT_ANIM_SMALL_CALL_START) && (anim.curFrame >= 18.0f)) ||
            (self->animIndex == GIANT_ANIM_SMALL_CALL_LOOP)) {
            Actor_PlaySfx_Flagged(&self->actor, NA_SE_EV_KYOJIN_SIGN);
        }
    }
}
}
