/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Tk/z_en_tk.c: func_80AEE4D0. `this` is `self`. func_80AEE650 is static: MM3D inlines it.
 * MM3D's:
 * - the four frame events only happen in animation 3 (0x3BD6E0), and there is one more sound, 0x100042A, at frame 22
 *   (0x3BD73C)
 * - FUN_004ab850 reads the current frame (0x3BD6EC, 0x3BD704); FUN_004cfac0 is the frame test, with a step of 2/3
 *   (0x3BD748, 0x3BD770, 0x3BD7A8, 0x3BD840)
 * - the Big Poe is found within 200 units, mm's 80 (0x3BD7FC)
 * - at the end of animation 3 it changes to animation 8; mm calls func_80AEE650 whichever animation ends (0x3BD850)
 * - SkelAnime_GetEndFrame reads the end frame: armlink puts its load in place of the call (0x3BD834,
 *   symbols/removed.csv)
 * - FUN_003bbc10 stands where mm has func_80AEE6B8 (0x3BD88C). */
#include "game/actors/En_Tk/z_en_tk.h"

extern "C" {

static void func_80AEE650(EnTk* self, PlayState* play) {
    if (self->unk_36C < ARRAY_COUNT(self->unk_324)) {
        Math_Vec3f_Copy(&self->unk_324[self->unk_36C], &self->actor.world.pos);
        self->unk_36C++;
    }
    self->actionFunc = FUN_003bbc10;
}

void func_80AEE4D0(EnTk* self, PlayState* play) {
    Actor* bigPoe;

    if (self->animIndex == 3) {
        if ((FUN_004ab850(&self->skelAnime) > 33.0f) && (FUN_004ab850(&self->skelAnime) < 41.0f)) {
            func_800BBFB0(play, &self->unk_2B4, 10.0f, 2, 50, 30, 1);
        }

        if (FUN_004cfac0(&self->skelAnime, 22.0f, 2.0f / 3)) {
            Actor_PlaySfx(&self->actor, 0x100042A);
        }

        if (FUN_004cfac0(&self->skelAnime, 33.0f, 2.0f / 3)) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_DIG_UP);
        }

        if (!(self->unk_2CA & 0x20)) {
            if (FUN_004cfac0(&self->skelAnime, 37.0f, 2.0f / 3)) {
                bigPoe = NULL;
                do {
                    bigPoe = SubS_FindActor(play, bigPoe, ACTORCAT_PROP, ACTOR_EN_BIGPO);

                    if (bigPoe != NULL) {
                        if ((bigPoe->params == 3) && (Actor_WorldDistXYZToActor(&self->actor, bigPoe) < 200.0f)) {
                            bigPoe->params = 4;
                            self->unk_2CA |= 0x20;
                            self->unk_2E4++;
                        }
                        bigPoe = bigPoe->next;
                    }
                } while (bigPoe != NULL);
            }
        }
    }

    if (FUN_004cfac0(&self->skelAnime, SkelAnime_GetEndFrame(&self->skelAnime), 2.0f / 3)) {
        if (self->animIndex == 3) {
            SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, D_00686024, 8, &self->animIndex);
        } else {
            func_80AEE650(self, play);
        }
    }
}
}
