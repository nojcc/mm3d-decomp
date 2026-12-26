/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dg/z_en_dg.c:
 * EnDg_Thrown. Its own file so the bark helpers in the other units stay inlined.
 * MM3D's: gravity is -3, the landing sound is NA_SE_EV_MONKEY_WALK, and only a human can pick the dog up.
 * While animation 11 plays, the idle setup waits for curFrame to reach endFrame. Otherwise the sit timer
 * runs, and when it expires a set unk_7E4 is cleared or the lying-down animation starts.
 */
#include "game/actors/En_Dg/z_en_dg.h"

extern "C" {

#ifdef NON_MATCHING
// 19 off. play is kept in r7 and the player in r6; the game keeps play in r6 and the player in r7, and the
// zero and the timer follow that. The landing, the animation-11 frame test and the sit timer already match.
void EnDg_Thrown(EnDg* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        if (self->dogFlags & DOG_FLAG_THROWN) {
            self->dogFlags &= ~DOG_FLAG_THROWN;
            Actor_PlaySfx(&self->actor, NA_SE_EV_MONKEY_WALK);
        }

        self->actor.speed = 0.0f;
        self->actor.gravity = -3.0f;
        if (player->transformation == PLAYER_FORM_HUMAN) {
            EnDg_TryPickUp(self, play);
        }
    }

    if (self->skelAnime.unk_3C.animation == (struct AnimationHeader*)11) {
        if (self->skelAnime.unk_3C.curFrame >= self->skelAnime.unk_3C.endFrame) {
            self->grabState = DOG_GRAB_STATE_NONE;
            EnDg_SetupIdleMove(self, play);
            self->actionFunc = EnDg_IdleMove;
        }
    } else if (DECR(self->sitAfterThrowTimer) == 0) {
        if (self->unk_7E4 == 0) {
            EnDg_ChangeAnim(&self->skelAnime, sEnDgAnimationInfo, DOG_ANIM_LYING_DOWN_START);
        } else {
            self->unk_7E4 = 0;
        }
    }

    Actor_MoveWithGravity(&self->actor);
}
#endif
}
