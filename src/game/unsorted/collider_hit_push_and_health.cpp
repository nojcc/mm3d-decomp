/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_003b8094 (0x3B8094): when its cylinder was hit, takes the damage, starts the next action with its timers and
 * works out its push. Written from the game's code: no counterpart in mm was found. */
#include "global.h"
#include "unk_2fb994.h"

extern "C" {

#ifdef NON_MATCHING
// About 13 words off: the game shares one call of Actor_PlaySfx (0x3B81B8), and stores 23 after a load (0x3B80C4).
void FUN_003b8094(Unk2FB994* self, PlayState* play) {
    Vec3f push;

    if ((self->unk_0210 == 0) && (self->collider.base.acFlags & AC_HIT)) {
        self->collider.base.acFlags &= ~AC_HIT;
        self->unk_0210 = 23;
        if (self->collider.elem.acHitElem->atDmgInfo.dmgFlags & 0x80) {
            FUN_00512adc(play, &self->collider.elem, 1);
            self->action = (void*)FUN_002fb994;
            self->timers[0] = 75;
            self->actor.speed = 0.0f;
            return;
        }
        self->unk_0212 = 23;
        self->actor.colChkInfo.health -= self->actor.colChkInfo.damage;
        self->action = (void*)FUN_002fb054;
        if (self->actor.colChkInfo.damage != 0) {
            FUN_00512adc(play, &self->collider.elem, 0);
            Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
        } else {
            FUN_00512adc(play, &self->collider.elem, 1);
        }
        if ((s8)self->actor.colChkInfo.health <= 0) {
            self->unk_0202 = 2;
            self->unk_5876 = 1;
            self->unk_5877 = 0;
            self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
            Enemy_StartFinishingBlow(play, &self->actor);
            Actor_PlaySfx(&self->actor, 0x1000676);
        } else {
            self->unk_0202 = 10;
            self->timers[0] = 23;
            Actor_PlaySfx(&self->actor, 0x1000675);
        }
        Mtx_RotateYS(&self->actor.modelMtx, self->actor.yawTowardsPlayer, MTXMODE_NEW);
        Mtx_MultVecZ(&self->actor.modelMtx, -20.0f, &push);
        self->pushX = push.x;
        self->pushZ = push.z;
    }
}
#endif
}
