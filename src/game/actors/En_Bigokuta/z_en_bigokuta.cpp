/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bigokuta/z_en_bigokuta.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's in
 * EnBigokuta_IdleAboveWater: before the grab it tests the line of sight from 40 units above the Big Octo to 40 above
 * the player (BgCheck_EntityLineTest1), play->grabPlayer takes a third argument (0), and FUN_004d06c0 follows a
 * successful grab. EnBigokuta_SetupSuckInPlayer changes to the idle animation through its handle (FUN_0048e844)
 * at frame 19 (mm's 12) and holds the player 99 units out (mm's 66, scaled by 3 / 2); CutsceneManager_Queue takes
 * MM3D's second argument. EnBigokuta_IdleAboveWater does not match yet (NON_MATCHING).
 * EnBigokuta_SuckInPlayer calls FUN_004d06c0 after its Math_StepToF, counts timer up to 14 (mm's 9) and holds the
 * player 99 units out (mm's 66); EnBigokuta_SetupHoldPlayer (static: MM3D inlines it) sets timer to 18 (mm's 12). */
#include "game/actors/En_Bigokuta/z_en_bigokuta.h"

extern "C" {

s32 FUN_00260c28(PlayState* play, Actor* thisx) {
    return Snap_ValidatePictograph(play, thisx, PICTO_VALID_BIG_OCTO, &thisx->focus.pos, &thisx->shape.rot, 280.0f,
                                   1800.0f, -1);
}

#ifdef NON_MATCHING
// 4 words off: the game loads 40.0f before it reads the player and copies world.pos; armcc loads it after the copy.
static void EnBigokuta_SetupSuckInPlayer(EnBigokuta* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    player->actor.parent = &self->actor;
    self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
    Math_Vec3f_Copy(&self->playerPos, &player->actor.world.pos);
    self->timer = 0;

    FUN_0048e844(&self->skelAnime, &gBigOctoIdleAnim, 1.0f, 19.0f, 19.0f, ANIMMODE_ONCE, -3.0f);
    CutsceneManager_Queue(self->actor.csId, 1);

    self->playerHoldPos.x = (Math_SinS(self->actor.shape.rot.y) * 99.0f) + self->actor.world.pos.x;
    self->playerHoldPos.y = (self->actor.home.pos.y - 49.5f) + 42.899998f;
    self->playerHoldPos.z = (Math_CosS(self->actor.shape.rot.y) * 99.0f) + self->actor.world.pos.z;

    Actor_PlaySfx(&self->actor, NA_SE_EN_SLIME_DEAD);
    self->actionFunc = EnBigokuta_SuckInPlayer;
}

void EnBigokuta_IdleAboveWater(EnBigokuta* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    Math_StepToF(&self->actor.world.pos.y, self->actor.home.pos.y - 16.5f, 2.5f);
    Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 5, 0x1000);

    if ((self->actor.xzDistToPlayer > 400.0f) || (self->actor.playerHeightRel > 200.0f)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_DAIOCTA_SINK);
        EnBigokuta_SetupIdle(self);
    } else if (self->actor.xzDistToPlayer < 200.0f) {
        Player* player = GET_PLAYER(play);
        Vec3f posA;
        Vec3f posB;
        Vec3f posResult;
        CollisionPoly* poly;
        s32 bgId;

        Math_Vec3f_Copy(&posA, &self->actor.world.pos);
        posA.y += 40.0f;
        Math_Vec3f_Copy(&posB, &player->actor.world.pos);
        posB.y += 40.0f;
        if (!BgCheck_EntityLineTest1(&play->colCtx, &posA, &posB, &posResult, &poly, true, false, false, true, &bgId) &&
            play->grabPlayer(play, GET_PLAYER(play), 0)) {
            FUN_004d06c0(play);
            EnBigokuta_SetupSuckInPlayer(self, play);
        }
    }
}
#endif

static void EnBigokuta_SetupHoldPlayer(EnBigokuta* self) {
    self->timer = 18;
    self->actionFunc = EnBigokuta_HoldPlayer;
}

void EnBigokuta_SuckInPlayer(EnBigokuta* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    EnBigokuta_UpdateOrSetupCam(self, play);
    FUN_004cfab0(&self->skelAnime);
    Math_StepToF(&self->actor.world.pos.y, self->actor.home.pos.y - 49.5f, 10.0f);
    FUN_004d06c0(play);

    if (self->timer < 14) {
        self->timer++;
    }

    player->av2.actionVar2 = 0;
    Math_Vec3f_Copy(&player->actor.world.pos, &self->playerPos);
    if (Math_Vec3f_StepTo(&player->actor.world.pos, &self->playerHoldPos, sqrtf(self->timer) * 5.0f) < 0.1f) {
        s16 rotY = self->actor.shape.rot.y;

        if (Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.home.rot.y, 0x800)) {
            EnBigokuta_SetupHoldPlayer(self);
        }

        self->playerHoldPos.x = (Math_SinS(self->actor.shape.rot.y) * 99.0f) + self->actor.world.pos.x;
        self->playerHoldPos.y = (self->actor.home.pos.y - 49.5f) + 42.899998f;
        self->playerHoldPos.z = (Math_CosS(self->actor.shape.rot.y) * 99.0f) + self->actor.world.pos.z;

        Math_Vec3f_Copy(&player->actor.world.pos, &self->playerHoldPos);
        Math_Vec3f_Copy(&self->playerPos, &player->actor.world.pos);
        player->actor.shape.rot.y += BINANG_SUB(self->actor.shape.rot.y, rotY);
    } else {
        Math_Vec3f_Copy(&self->playerPos, &player->actor.world.pos);
        player->actor.velocity.y = 0.0f;
    }
}
}
