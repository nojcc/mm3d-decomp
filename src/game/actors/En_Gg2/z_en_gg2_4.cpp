/* armcc 5.04 b82 matched TU. */
/* func_80B3B21C (0x298278): stands until its player is near and sees it. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Gg2/z_en_gg2.h"

extern "C" {

void func_80B3B21C(EnGg2* self, PlayState* play) {
    self->actor.speed = 0.0f;
    if ((s32)self->skelAnime.unk_3C.animation == 12) {
        if (FUN_0022dc60(&self->skelAnime,
                         FUN_00240c08(&self->skelAnime, sEnGg2AnimationInfo[self->animIndex].animation), 2.0f / 3.0f)) {
            Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnGg2AnimationInfo, 21);
        }
    }
    if (self->actor.xzDistToPlayer < 100.0f && (self->actor.flags & 0x80)) {
        switch ((s32)self->skelAnime.unk_3C.animation) {
            case 18:
                Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnGg2AnimationInfo, 22);
                break;
            default:
                Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnGg2AnimationInfo, 6);
                break;
        }
        self->csId = CutsceneManager_GetAdditionalCsId(self->csId);
        self->actionFunc = FUN_003cea40;
    }
}
}
