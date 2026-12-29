/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Char02/z_dm_char02.c.
 * DmChar02_HandleCutscene. `this` is `self`. DmChar02_ChangeAnim is static: MM3D inlines it. MM3D's: the last frame is
 * FUN_00240c08, which takes the skeleton (0x2CD8D8); animation 72 (the table's third, mm's DMCHAR02_ANIM_JUGGLE)
 * plays 1.5 times as fast and sets unk_89, which the others clear (0x2CD8EC to 0x2CD8FC, 0x2CD998 to 0x2CD9B8); and the
 * frame test is FUN_004cfac0 with a step of 2/3 (0x2CD938). */
#include "game/actors/Dm_Char02/z_dm_char02.h"

extern "C" {

static void DmChar02_ChangeAnim(SkelAnime* skelAnime, AnimationInfo* animInfo, u16 animIndex) {
    f32 endFrame;
    f32 playSpeed;

    animInfo += animIndex;

    if (animInfo->frameCount < 0.0f) {
        endFrame = FUN_00240c08(skelAnime, animInfo->animation);
    } else {
        endFrame = animInfo->frameCount;
    }

    playSpeed = animInfo->playSpeed;
    if (animInfo->animation == (struct AnimationHeader*)72) {
        playSpeed *= 1.5f;
        SkelAnime_SetUnk89(skelAnime, true);
    } else {
        SkelAnime_SetUnk89(skelAnime, false);
    }

    FUN_0046bf8c(skelAnime, animInfo->animation, playSpeed, animInfo->startFrame, endFrame, animInfo->mode,
                 animInfo->morphFrames);
}

void DmChar02_HandleCutscene(DmChar02* self, PlayState* play) {
    u8 changeAnim = true;
    s32 cueChannel;

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_131)) {
        cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_131);
        if (play->csCtx.curFrame == play->csCtx.actorCues[cueChannel]->startFrame) {
            switch (play->csCtx.actorCues[cueChannel]->id) {
                default:
                    self->animIndex = DMCHAR02_ANIM_HIT_GROUND;
                    changeAnim = false;
                    break;

                case 1:
                    self->animIndex = DMCHAR02_ANIM_HIT_GROUND;
                    break;

                case 2:
                    self->animIndex = DMCHAR02_ANIM_TURN_AROUND;
                    break;

                case 4:
                    self->animIndex = DMCHAR02_ANIM_FALL;
                    break;
            }

            if (changeAnim) {
                DmChar02_ChangeAnim(&self->skelAnime, &D_00669AE8[self->animIndex], 0);
            }
        }

        Cutscene_ActorTranslateAndYaw(&self->actor, play, cueChannel);
    }

    if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
        if (self->animIndex == DMCHAR02_ANIM_TURN_AROUND) {
            self->animIndex++;
            DmChar02_ChangeAnim(&self->skelAnime, &D_00669AE8[self->animIndex], 0);
        }
    }
}
}
