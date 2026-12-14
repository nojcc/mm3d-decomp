/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Dm_Ah/z_dm_ah.c: FUN_0051a588, mm's DmAh_HandleCutscene. Its own file so the copy in
 * z_dm_ah_2.cpp keeps its table and fields. `this` is `self`. The cue command is 0x232. The animation table is
 * sDmAhEarlyAnimationInfo at 0x668C70, and the cue, anim and playing flag are at 0x92E, 0x944 and 0x94C. */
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

    if (self->earlyAnimIndex != animIndex) {
        self->earlyAnimIndex = animIndex;
        didAnimChange = SubS_ChangeAnimationByInfoS(&self->skelAnime, sDmAhEarlyAnimationInfo, animIndex);
    }
    return didAnimChange;
}

void FUN_0051a588(DmAh* self, PlayState* play) {
    s32 csAnimIndex[] = {
        DMAH_ANIM_0, DMAH_ANIM_0, DMAH_ANIM_0, DMAH_ANIM_0, DMAH_ANIM_0,
    };
    u16 cueId;
    s32 cueChannel;

    if (play->csCtx.state != CS_STATE_IDLE) {
        if (!self->earlyIsCutscenePlaying) {
            self->earlyCueId = 255;
            self->earlyIsCutscenePlaying = true;
            self->earlyPrevAnimIndex = self->earlyAnimIndex;
        }
        if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_562)) {
            cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_562);
            cueId = play->csCtx.actorCues[cueChannel]->id;
            if (self->earlyCueId != (u8)cueId) {
                self->earlyCueId = cueId;
                DmAh_ChangeAnim(self, csAnimIndex[cueId]);
            }
            Cutscene_ActorTranslateAndYaw(&self->actor, play, cueChannel);
        }
    } else if (self->earlyIsCutscenePlaying) {
        self->earlyIsCutscenePlaying = false;
        DmAh_ChangeAnim(self, self->earlyPrevAnimIndex);
    }
}
}
