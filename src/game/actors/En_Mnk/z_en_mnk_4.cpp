/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Mnk/z_en_mnk.c.
 * func_80AB92CC. `this` is `self`, and mm's PictoActor is the actor. EnMnk_Monkey_SetAnim is static: MM3D inlines it.
 * MM3D's: WEEKEVENTREG_29_80 is set when an animation ends (0x576868), and animation 11 plays a sound at frame 8
 * (0x5769CC to 0x5769F0). The frame is read through SkelAnimeUnk3C's GetCurFrame, the getter the three EnKaizoku
 * functions named at its declaration (z3Dactor.h) need too: the game loads the frame into a core register (0x5769A8).
 */
#include "game/actors/En_Mnk/z_en_mnk.h"

extern "C" {

static void EnMnk_Monkey_SetAnim(EnMnk* self, s32 animIndex) {
    EnMnk_Monkey_ChangeAnim(self, animIndex, ANIMMODE_LOOP, -5.0f);
}

void func_80AB92CC(EnMnk* self, PlayState* play) {
    s16 cueId = 0;

    if (SkelAnime_Update(&self->skelAnime)) {
        switch (self->cueId) {
            case 2:
                EnMnk_Monkey_SetAnim(self, 13);
                break;

            case 3:
                EnMnk_Monkey_SetAnim(self, 0);
                break;

            case 4:
                EnMnk_Monkey_SetAnim(self, 0);
                break;

            default:
                break;
        }
        SkelAnime_Update(&self->skelAnime);
        SET_WEEKEVENTREG(WEEKEVENTREG_29_80);
    }

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_106)) {
        Cutscene_ActorTranslateAndYaw(&self->actor, play, Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_106));
        cueId = play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_106)]->id;
    }

    if ((cueId == 0) && (self->animIndex != 0)) {
        EnMnk_Monkey_SetAnim(self, 0);
    } else if (self->cueId != cueId) {
        switch (cueId) {
            case 1:
                EnMnk_Monkey_ChangeAnim(self, 0, ANIMMODE_LOOP, 0.0f);
                break;

            case 2:
                EnMnk_Monkey_ChangeAnim(self, 12, ANIMMODE_ONCE, 0.0f);
                self->unk_3E0 = 6;
                break;

            case 3:
                EnMnk_Monkey_ChangeAnim(self, 11, ANIMMODE_ONCE, 0.0f);
                break;

            case 4:
                EnMnk_Monkey_ChangeAnim(self, 14, ANIMMODE_ONCE, -5.0f);
                break;

            default:
                break;
        }
        self->cueId = cueId;
    }

    if (self->animIndex == 11) {
        if ((self->skelAnime.unk_3C.GetCurFrame() >= 8.0f) && (self->skelAnime.unk_3C.GetCurFrame() < 14.0f)) {
            self->unk_3E0 = 2;
        } else {
            self->unk_3E0 = 0;
        }
        if (FUN_0022dc60(&self->skelAnime, 8.0f, 2.0f / 3.0f)) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_MONKEY_VO_REWARD);
        }
    }
}
}
