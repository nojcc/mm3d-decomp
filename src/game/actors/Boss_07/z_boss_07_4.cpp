/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Boss_07/z_boss_07.c.
 * Boss07_Wrath_Idle, with Boss07_SmoothStop, Boss07_Wrath_SetupThrowTop and Boss07_Wrath_SetupTryGrab inlined. `this`
 * is `self`. MM3D's:
 *   - the lower whip's fields are stored first (0x573404), and the chance to grab is 1.3 (0x57350C), so always;
 *   - the attack's setup takes one more argument, -1 (0x57355C);
 *   - throwing the top also sets whipWrapEndOffset and whipWrapStartIndex (0x5734F8), and grabbing
 *     subAction (0x573554). */
#include "game/actors/Boss_07/z_boss_07.h"

extern "C" {

#ifdef NON_MATCHING
static void Boss07_Wrath_SetupThrowTop(Boss07* self, PlayState* play) {
    self->actionFunc = FUN_00251d2c;
    FUN_00515538(&self->skelAnime, (struct AnimationHeader*)11, -5.0f);
    self->animEndFrame = FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)11);
    self->frameCounter = 0;
    self->whipWrapEndOffset = -1;
    self->whipWrapStartIndex = 0;
}

static void Boss07_Wrath_SetupTryGrab(Boss07* self, PlayState* play) {
    self->actionFunc = FUN_0055d5d8;
    FUN_00515538(&self->skelAnime, (struct AnimationHeader*)12, -5.0f);
    self->animEndFrame = FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)12);
    self->frameCounter = 0;
    self->subAction = 20;
}

// 11 words off: the base registers and the order of the two whips' stores (0x5733F0 to 0x573424).
void Boss07_Wrath_Idle(Boss07* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    FUN_004cfab0(&self->skelAnime);
    Boss07_SmoothStop(self, 2.0f);

    self->leftWhip.mobility = self->rightWhip.mobility = 0.7f;
    self->leftWhip.gravity = self->rightWhip.gravity = -15.0f;
    self->leftWhip.deceleration = self->rightWhip.deceleration = 2.0f;
    self->leftWhip.tension = self->rightWhip.tension = 0.0f;

    if ((self->actor.xzDistToPlayer <= 200.0f) && (player->actor.world.pos.y < 10.0f)) {
        if (Rand_ZeroOne() < 0.3f) {
            self->actor.xzDistToPlayer = 250.0f;
        }

        Boss07_Wrath_SetupAttack(self, play, -1);
    } else if (self->timers[0] == 0) {
        if (KREG(78) == 1) {
            Boss07_Wrath_SetupThrowTop(self, play);
        } else if ((s8)self->actor.colChkInfo.health >= 28) {
            Boss07_Wrath_SetupAttack(self, play, -1);
        } else if (((s8)self->actor.colChkInfo.health <= 12) && (Rand_ZeroOne() < 0.65f)) {
            Boss07_Wrath_SetupThrowTop(self, play);
        } else if (Rand_ZeroOne() < 1.3f) {
            Boss07_Wrath_SetupTryGrab(self, play);
        } else {
            Boss07_Wrath_SetupAttack(self, play, -1);
        }
    }

    Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0x1000);
    self->canEvade = true;
}
#endif
}
