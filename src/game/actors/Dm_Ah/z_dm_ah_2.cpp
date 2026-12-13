/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Dm_Ah/z_dm_ah.c: FUN_0051a74c, mm's DmAh_HandleCutscene. Its own file so DmAh_ChangeAnim
 * inlines here and stays inlined in z_dm_ah.cpp. `this` is `self`. The cue command is 0x232. The animation table is at
 * 0x668CC4. */
#include "game/actors/Dm_Ah/z_dm_ah.h"

extern "C" {

#define CS_CMD_ACTOR_CUE_562 0x232

typedef enum {
    /* -1 */ DMAH_ANIM_NONE = -1,
    /*  0 */ DMAH_ANIM_0,
    /*  1 */ DMAH_ANIM_1,
    /*  2 */ DMAH_ANIM_MAX
} DmAhAnimation;

static s32 DmAh_ChangeAnim(DmAh* self, s32 animIndex) {
    s32 didAnimChange = false;

    if (self->animIndex != animIndex) {
        self->animIndex = animIndex;
        didAnimChange = SubS_ChangeAnimationByInfoS(&self->skelAnime, sDmAhCsAnimationInfo, animIndex);
    }
    return didAnimChange;
}

void FUN_0051a74c(DmAh* self, PlayState* play) {
    s32 csAnimIndex[] = {
        DMAH_ANIM_0, DMAH_ANIM_0, DMAH_ANIM_0, DMAH_ANIM_0, DMAH_ANIM_0,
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
                DmAh_ChangeAnim(self, csAnimIndex[cueId]);
            }
            Cutscene_ActorTranslateAndYaw(&self->actor, play, cueChannel);
        }
    } else if (self->isCutscenePlaying) {
        self->isCutscenePlaying = false;
        DmAh_ChangeAnim(self, self->prevAnimIndex);
    }
}
}
