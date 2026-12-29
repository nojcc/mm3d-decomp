/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Jgame_Tsn/z_en_jgame_tsn.c.
 * EnJgameTsn_Update, the update of the actor's profile. `this` is `self`. MM3D's: when animation 4 ends it changes to
 * 1, and when 5 or 3 ends to 2 (0x49E2E4 to 0x49E33C). */
#include "game/actors/En_Jgame_Tsn/z_en_jgame_tsn.h"

extern "C" {

#ifdef NON_MATCHING
// 67 words off: armcc keeps the constants 0 and 1 in registers, where the game loads them again (0x49E2F0).
static void EnJgameTsn_UpdateCollider(EnJgameTsn* self, PlayState* play) {
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}

static void EnJgameTsn_Blink(EnJgameTsn* self, PlayState* play) {
    Actor_TrackPlayer(play, &self->actor, &self->headRot, &self->torsoRot, self->actor.focus.pos);

    if (DECR(self->blinkTimer) == 0) {
        self->blinkTimer = FUN_001f7488(60, 60);
    }

    if ((self->blinkTimer == 1) || (self->blinkTimer == 3)) {
        self->eyeIndex = 1;
    } else {
        self->eyeIndex = 0;
    }
}

void EnJgameTsn_Update(Actor* thisx, PlayState* play) {
    EnJgameTsn* self = (EnJgameTsn*)thisx;
    struct AnimationHeader* animation;

    self->actionFunc(self, play);

    FUN_004cfab0(&self->skelAnime);
    animation = self->skelAnime.unk_3C.animation;
    if (FUN_0022dc60(&self->skelAnime, FUN_00240c08(&self->skelAnime, animation), 2.0f / 3.0f)) {
        if (animation == (struct AnimationHeader*)4) {
            self->skelAnime.unk_89 = 1;
            Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnJgameTsnAnimationInfo, 1);
        } else if ((animation == (struct AnimationHeader*)5) || (animation == (struct AnimationHeader*)3)) {
            self->skelAnime.unk_89 = 0;
            Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnJgameTsnAnimationInfo, 2);
        }
    }

    EnJgameTsn_UpdateCollider(self, play);
    EnJgameTsn_Blink(self, play);
}
#endif
}
