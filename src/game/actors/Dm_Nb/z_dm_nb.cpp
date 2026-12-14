/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Nb/z_dm_nb.c.
 * FUN_0051dc20, mm's DmNb_HandleCutscene. The candidate list calls this DmAh_HandleCutscene; that function is already
 * matched at 0x51A74C. This copy's fields are at 0x5C8 and its animation table is 0x669ECC.
 * DmNb_ChangeAnim is static, so it is inlined. The cue command is 0x232. `this` is `self`. */
#include "game/actors/Dm_Nb/z_dm_nb.h"

extern "C" {

#define CS_CMD_ACTOR_CUE_562 0x232

typedef enum {
    /* 0 */ DMNB_ANIM_0,
    /* 1 */ DMNB_ANIM_MAX
} DmNbAnimation;

static s32 DmNb_ChangeAnim(DmNb* self, s32 animIndex) {
    s32 didAnimChange = false;

    if (self->animIndex != animIndex) {
        self->animIndex = animIndex;
        didAnimChange = SubS_ChangeAnimationByInfoS(&self->skelAnime, sDmNbAnimationInfo, animIndex);
    }
    return didAnimChange;
}

void FUN_0051dc20(DmNb* self, PlayState* play) {
    s32 csAnimIndex[] = {
        DMNB_ANIM_0, DMNB_ANIM_0, DMNB_ANIM_0, DMNB_ANIM_0, DMNB_ANIM_0,
    };
    u16 cueId;
    s32 cueChannel;

    if (play->csCtx.state != CS_STATE_IDLE) {
        if (!self->isCutscenePlaying) {
            self->cueId = 255;
            self->isCutscenePlaying = true;
            self->prevAnimIndex = self->animIndex;
        }
        if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_562)) {
            cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_562);
            cueId = play->csCtx.actorCues[cueChannel]->id;
            if (self->cueId != (u8)cueId) {
                self->cueId = cueId;
                DmNb_ChangeAnim(self, csAnimIndex[cueId]);
            }
            Cutscene_ActorTranslateAndYaw(&self->actor, play, cueChannel);
        }
    } else if (self->isCutscenePlaying) {
        self->isCutscenePlaying = false;
        DmNb_ChangeAnim(self, self->prevAnimIndex);
    }
}
}
