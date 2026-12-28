/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Demo_Syoten/z_demo_syoten.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_80C17008 starts
 * unk_3E6 at -14 (mm: -10) and counts it up while below 23 (mm: 15), func_80C16DD4 at -8 (mm: -6) while below 60
 * (mm: 40).
 * FUN_00474ee0 is mm's DemoSyoten_Update, unchanged. */
#include "game/actors/Demo_Syoten/z_demo_syoten.h"

extern "C" {

#ifdef NON_MATCHING
// 8 words off: in case 2 the game moves self into r0 for Actor_PlaySfx before the draw and unk_3E6 stores (and so
// loads the pointer and -8 into r2 and r1); armcc moves it after them. Dropping the pad tried.
void func_80C16DD4(DemoSyoten* self, PlayState* play) {
    s32 pad;
    u16 cueId;

    if (Cutscene_IsCueInChannel(play, self->cueType)) {
        cueId = play->csCtx.actorCues[Cutscene_GetCueChannel(play, self->cueType)]->id;
        if (self->cueId != cueId) {
            self->cueId = cueId;
            switch (cueId) {
                case 1:
                    self->actor.draw = NULL;
                    break;

                case 2:
                    self->actor.draw = DemoSyoten_Draw;
                    self->unk_3E6 = -8;
                    Actor_PlaySfx(&self->actor, NA_SE_IT_DM_FLYING_GOD_DASH);
                    break;
            }
        }

        if ((cueId == 2) && (self->unk_3E6 < 60)) {
            self->unk_3E6++;
        }
    } else {
        self->actor.draw = NULL;
    }
}
#endif

void func_80C17008(DemoSyoten* self, PlayState* play) {
    u16 cueId;

    if (Cutscene_IsCueInChannel(play, self->cueType)) {
        cueId = play->csCtx.actorCues[Cutscene_GetCueChannel(play, self->cueType)]->id;
        if (self->cueId != cueId) {
            self->cueId = cueId;
            switch (cueId) {
                case 1:
                    self->actor.draw = NULL;
                    break;

                case 2:
                    self->actor.draw = func_80C17690;
                    self->unk_3E6 = -14;
                    break;
            }
        }

        if ((cueId == 2) && (self->unk_3E6 < 23)) {
            self->unk_3E6++;
        }
    } else {
        self->actor.draw = NULL;
    }
}

void FUN_00474ee0(Actor* thisx, PlayState* play) {
    DemoSyoten* self = (DemoSyoten*)thisx;

    self->actionFunc(self, play);
}

} // extern "C"
