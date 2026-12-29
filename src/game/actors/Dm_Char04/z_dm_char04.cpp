/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Char04/z_dm_char04.c.
 * FUN_002cd9ec is mm's DmChar04_HandleCutscene. `this` is `self`. DmChar04_ChangeAnim is static: MM3D inlines it. The
 * two equal arms are mm's own (z_dm_char04.c:97 to 101); the game still reads the cue's id for that test (0x2CDA64,
 * 0x2CDA74). MM3D's: the cue's id is compared with cueId the other way round (0x2CDA50 to 0x2CDA58), as in
 * DmChar09_HandleCutscene, and the last frame is FUN_00240c08, which takes the skeleton (0x2CDA98). */
#include "game/actors/Dm_Char04/z_dm_char04.h"

extern "C" {

static void DmChar04_ChangeAnim(SkelAnime* skelAnime, AnimationInfo* animInfo, u16 animIndex) {
    f32 endFrame;

    animInfo += animIndex;

    if (animInfo->frameCount < 0.0f) {
        endFrame = FUN_00240c08(skelAnime, animInfo->animation);
    } else {
        endFrame = animInfo->frameCount;
    }

    FUN_0046bf8c(skelAnime, animInfo->animation, animInfo->playSpeed, animInfo->startFrame, endFrame, animInfo->mode,
                 animInfo->morphFrames);
}

void FUN_002cd9ec(DmChar04* self, PlayState* play) {
    u16 cueType = CS_CMD_ACTOR_CUE_113 + self->actor.params;

    if (Cutscene_IsCueInChannel(play, cueType)) {
        s32 cueChannel = Cutscene_GetCueChannel(play, cueType);

        if (play->csCtx.curFrame == play->csCtx.actorCues[cueChannel]->startFrame) {
            if (play->csCtx.actorCues[cueChannel]->id != self->cueId) {
                self->cueId = play->csCtx.actorCues[cueChannel]->id;
                if (play->csCtx.actorCues[cueChannel]->id == 1) {
                    self->animIndex = DMCHAR04_ANIM_0;
                } else {
                    self->animIndex = DMCHAR04_ANIM_0;
                }
                DmChar04_ChangeAnim(&self->skelAnime, &D_00669BA0[self->animIndex], 0);
            }
        }
        Cutscene_ActorTranslateAndYaw(&self->actor, play, cueChannel);
    } else {
        self->cueId = 99;
    }
}
}
