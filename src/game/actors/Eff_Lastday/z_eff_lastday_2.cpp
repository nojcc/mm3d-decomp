/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Eff_Lastday/z_eff_lastday.c: func_80BEBD0C, the actionFunc the actor's Init (0x41F55C) sets
 * with cue type 507 (0x41F5F0 to 0x41F60C). `this` is `self`. Where mm sets EffLastday_Draw, MM3D sets FUN_00474f74,
 * the draw slot of the profile at 0x66C32C. The NULL stored in draw just before it is mm's (z_eff_lastday.c, line 102).
 * MM3D's alpha grows by 7, not 10 (0x2ABEA0), and it plays a sound on frame 190 of the end_of_days cutscenes (0x2ABE54
 * to 0x2ABEFC); the sound's name isn't known. */
#include "game/actors/Eff_Lastday/z_eff_lastday.h"

extern "C" {

// mm's func_80BEBD0C.
void func_80BEBD0C(EffLastday* self, PlayState* play) {
    u16 cueId;
    s32 csId;
    s32 kijinCsId;

    if ((Cutscene_IsCueInChannel(play, self->cueType))) {
        Cutscene_ActorTranslateAndYaw(&self->actor, play, Cutscene_GetCueChannel(play, self->cueType));
        cueId = play->csCtx.actorCues[Cutscene_GetCueChannel(play, self->cueType)]->id;
        switch (cueId) {
            case EFFLASTDAY_ACTION_2:
                self->actor.draw = NULL;
                self->actor.draw = FUN_00474f74;
                if (self->alpha < 255) {
                    self->alpha += 7;
                }
                if (self->alpha > 255) {
                    self->alpha = 255;
                }
                self->step++;
                break;

            case EFFLASTDAY_ACTION_3:
                self->actor.draw = FUN_00474f74;
                break;

            default:
                self->actor.draw = NULL;
                self->alpha = 0;
                self->step = 0;
                break;
        }

        csId = FUN_001b2468(D_00623558, play);
        kijinCsId = FUN_001b2468(D_00623578, play);
        if (((CutsceneManager_GetCurrentCsId() == csId) && (csId != CS_ID_NONE)) ||
            ((CutsceneManager_GetCurrentCsId() == kijinCsId) && (kijinCsId != CS_ID_NONE))) {
            if (play->csCtx.curFrame == 190) {
                Audio_PlaySfx_2(0x1000452);
            }
        }
    } else {
        self->actor.draw = NULL;
    }
}
}
