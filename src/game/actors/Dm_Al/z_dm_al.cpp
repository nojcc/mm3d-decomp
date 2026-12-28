/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Dm_Al/z_dm_al.c: FUN_0051a74c, mm's DmAl_HandleCutscene, the action the
 * actor's init (0x2D9278, by its profile at 0x668CA4) sets, and FUN_002d9370, mm's DmAl_Destroy by the destroy slot of
 * the profile. `this` is `self`. mm's destroy is empty; MM3D's frees the skeleton. DmAl_ChangeAnim is static because
 * MM3D inlines it. The cue command is 0x232.
 * FUN_0034f2b8 is mm's DmAl_Draw, by the draw slot of the same profile. MM3D's only draws the skeleton with the
 * actor's model matrix (SkelAnime_DrawOpa, 0x34F2B8 to 0x34F2D8): no limb callbacks and no shawl. */
#include "game/actors/Dm_Al/z_dm_al.h"

extern "C" {

#define CS_CMD_ACTOR_CUE_562 0x232

static s32 DmAl_ChangeAnim(DmAl* self, s32 animIndex) {
    s32 didAnimChange = false;

    if (self->animIndex != animIndex) {
        self->animIndex = animIndex;
        didAnimChange = SubS_ChangeAnimationByInfoS(&self->skelAnime, sDmAlAnimationInfo, animIndex);
    }

    return didAnimChange;
}

void FUN_0051a74c(DmAl* self, PlayState* play) {
    s32 csAnimIndex[] = {
        MADAME_AROMA_ANIM_0, MADAME_AROMA_ANIM_0, MADAME_AROMA_ANIM_0, MADAME_AROMA_ANIM_0, MADAME_AROMA_ANIM_0,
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
                DmAl_ChangeAnim(self, csAnimIndex[cueId]);
            }
            Cutscene_ActorTranslateAndYaw(&self->actor, play, cueChannel);
        }
    } else if (self->isCutscenePlaying) {
        self->isCutscenePlaying = false;
        DmAl_ChangeAnim(self, self->prevAnimIndex);
    }
}

void FUN_002d9370(Actor* thisx, PlayState* play) {
    DmAl* self = (DmAl*)thisx;

    FUN_001fd148(&self->skelAnime);
}

void FUN_0034f2b8(Actor* thisx, PlayState* play) {
    DmAl* self = (DmAl*)thisx;

    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, NULL, &self->actor, 0);
}
}
