/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_And/z_en_and.c.
 * EnAnd_HandleCutscene is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_And/z_en_and.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: unk_CE8 is set when the cue's animation is 5 or later. 12 words off: the
// registers of the array's copy (0x52A9BC to 0x52A9D4).
static s32 EnAnd_ChangeAnim(EnAnd* self, s32 animIndex) {
    s32 didAnimChange = false;

    if (self->animIndex != animIndex) {
        self->animIndex = animIndex;
        didAnimChange = SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnAndAnimationInfo, animIndex);
    }
    return didAnimChange;
}

void EnAnd_HandleCutscene(EnAnd* self, PlayState* play) {
    s32 csAnimIndex[] = {
        ENAND_ANIM_0, ENAND_ANIM_1, ENAND_ANIM_2, ENAND_ANIM_3, ENAND_ANIM_5, ENAND_ANIM_7,
    };
    u16 cueId;
    s32 cueChannel;

    if (play->csCtx.state != CS_STATE_IDLE) {
        if (!self->isCutscenePlaying) {
            self->cueId = 255;
            self->isCutscenePlaying = true;
            self->prevAnimIndex = self->animIndex;
        }
        if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_565)) {
            cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_565);
            cueId = play->csCtx.actorCues[cueChannel]->id;
            if (self->cueId != (u8)cueId) {
                self->cueId = cueId;
                EnAnd_ChangeAnim(self, csAnimIndex[cueId]);
                if (csAnimIndex[cueId] >= ENAND_ANIM_5) {
                    self->unk_CE8 = true;
                } else {
                    self->unk_CE8 = false;
                }
            }
            switch (self->cueId) {
                case 3:
                case 4:
                    if ((self->animIndex == ENAND_ANIM_3) || (self->animIndex == ENAND_ANIM_5)) {
                        if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
                            EnAnd_ChangeAnim(self, self->animIndex + 1);
                        }
                    }
                    break;

                default:
                    break;
            }
            Cutscene_ActorTranslateAndYaw(&self->actor, play, cueChannel);
        }
    } else if (self->isCutscenePlaying) {
        self->isCutscenePlaying = false;
        EnAnd_ChangeAnim(self, self->prevAnimIndex);
    }
}
#endif
}
