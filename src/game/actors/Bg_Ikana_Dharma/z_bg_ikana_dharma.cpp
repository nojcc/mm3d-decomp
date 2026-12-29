/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ikana_Dharma/z_bg_ikana_dharma.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the file-level
 * sFirstHitBgIkanaDharma lives in PlayState; BgIkanaDharma_SpawnEffects is static (MM3D inlines it); and before
 * BgIkanaDharma_WaitForCutsceneToEnd kills the piece it sets switch flag 35 if unk_270 is set (not in mm).
 * BgIkanaDharma_Update (NON_MATCHING) is mm's.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/Bg_Ikana_Dharma/z_bg_ikana_dharma.h"

extern "C" {

#ifdef NON_MATCHING
// 34 words off: the game reloads scale.x and scale.y from the actor after storing scale.x and scale.z, and reaches
// unk_270 through the this + 0x200 base it keeps for cutsceneFramesRemaining; armcc forwards the stored values (with
// the helper defined after its caller too).
static void BgIkanaDharma_SpawnEffects(BgIkanaDharma* self, PlayState* play) {
    s32 pad;
    Vec3f pos;
    Vec3f velocity;
    Vec3f accel;
    s32 i;
    f32 initialRadius = self->dyna.actor.scale.x * 200.0f;
    f32 initialY = self->dyna.actor.scale.y * 50.0f;

    for (i = 0; i < 4; i++) {
        f32 speed = (Rand_ZeroOne() * 5.0f) + 5.0f;
        s16 angle = (Rand_Next() >> 0x12) + self->dyna.actor.world.rot.y + 0x6000;
        f32 dirX = Math_SinS(angle);
        f32 dirZ = Math_CosS(angle);

        pos.x = (dirX * initialRadius) + self->dyna.actor.world.pos.x;
        pos.y = self->dyna.actor.world.pos.y + initialY;
        pos.z = (dirZ * initialRadius) + self->dyna.actor.world.pos.z;
        velocity.x = speed * dirX;
        velocity.y = Rand_ZeroOne() + 0.5f;
        velocity.z = speed * dirZ;
        accel.x = velocity.x * -0.05f;
        accel.y = -0.15f;
        accel.z = velocity.z * -0.05f;
        EffectSsKirakira_SpawnSmallYellow(play, &pos, &velocity, &accel);
    }
}

void BgIkanaDharma_WaitForCutsceneToEnd(BgIkanaDharma* self, PlayState* play) {
    if (self->cutsceneFramesRemaining > 0) {
        self->cutsceneFramesRemaining--;

        if (self->cutsceneFramesRemaining == 0) {
            if (play->sFirstHitBgIkanaDharma == &self->dyna.actor) {
                play->sFirstHitBgIkanaDharma = NULL;
            }

            CutsceneManager_Stop(self->dyna.actor.csId);
        }
    }

    if (Math_StepToF(&self->dyna.actor.scale.y, 0.0f, 1.0f / 300.0f)) {
        if (self->unk_270) {
            Flags_SetSwitch(play, 35);
        }
        Actor_Kill(&self->dyna.actor);
        return;
    }

    self->dyna.actor.scale.x = self->dyna.actor.scale.y * 3.0f;
    self->dyna.actor.scale.z = self->dyna.actor.scale.y * 3.0f;
    BgIkanaDharma_SpawnEffects(self, play);
}
#endif

#ifdef NON_MATCHING
// 2 words off: the game copies thisx to r4 before play to r5, armcc the other way round.
void BgIkanaDharma_Update(Actor* thisx, PlayState* play) {
    BgIkanaDharma* self = (BgIkanaDharma*)thisx;

    self->actionFunc(self, play);
    if (self->actionFunc == BgIkanaDharma_WaitForHit) {
        DynaPolyActor* actorBelow;
        s32 pad[2];

        func_800B4AEC(play, &self->dyna.actor, 30.0f);
        actorBelow = DynaPoly_GetActor(&play->colCtx, self->dyna.actor.floorBgId);
        if (actorBelow == NULL) {
            Actor_MoveWithGravity(&self->dyna.actor);
            Actor_UpdateBgCheckInfo(play, &self->dyna.actor, 0.0f, 0.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);
            if (self->dyna.actor.bgCheckFlags & BGCHECKFLAG_GROUND_TOUCH) {
                s16 quakeIndex = Quake_Request(GET_ACTIVE_CAM(play), QUAKE_TYPE_3);

                Quake_SetSpeed(quakeIndex, 21536);
                Quake_SetPerturbations(quakeIndex, 4, 0, 0, 0);
                Quake_SetDuration(quakeIndex, 12);

                Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_BLOCK_BOUND);
            }
        } else {
            if (actorBelow->actor.id == ACTOR_BG_IKANA_DHARMA) {
                self->dyna.actor.world.pos.y = actorBelow->actor.world.pos.y + 60.0f;
            } else {
                CopyF32(&self->dyna.actor.world.pos.y, &self->dyna.actor.floorHeight);
            }

            self->dyna.actor.velocity.y = 0.0f;
        }
    } else {
        f32 wallCheckRadius = self->dyna.actor.scale.x * 300.0f;
        wallCheckRadius = CLAMP_MIN(wallCheckRadius, 2.0f);

        Actor_MoveWithGravity(&self->dyna.actor);
        Actor_UpdateBgCheckInfo(play, &self->dyna.actor, 20.0f, wallCheckRadius, 0.0f,
                                UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4);
    }

    Actor_SetFocus(&self->dyna.actor, 40.0f);
}
#endif

#ifdef NON_MATCHING
// 6 words off: the order of the cylinder call's arguments (0x583508), how the angle difference is halved (0x583558),
// and the move before the speed store (0x58356C).
static void BgIkanaDharma_SetupStartCutscene(BgIkanaDharma* self) {
    CutsceneManager_Queue(self->dyna.actor.csId, 1);
    self->actionFunc = BgIkanaDharma_StartCutscene;
}

void BgIkanaDharma_WaitForHit(BgIkanaDharma* self, PlayState* play) {
    s32 wasHit = (self->collider.base.acFlags & AC_HIT) != 0;
    Player* player = GET_PLAYER(play);
    BgIkanaDharma* self2 = self;
    s32 tempAngle1;
    s32 tempAngle2;

    if (wasHit) {
        self->collider.base.acFlags &= ~AC_HIT;
    }

    if (wasHit && (play->sFirstHitBgIkanaDharma == NULL)) {
        play->sFirstHitBgIkanaDharma = &self2->dyna.actor;
        Flags_SetSwitch(play, BGIKANADHARMA_GET_SWITCH_FLAG(&self->dyna.actor));
        tempAngle1 = BINANG_ADD(self->dyna.actor.yawTowardsPlayer, 0x8000);
        tempAngle2 = (BINANG_SUB(player->actor.shape.rot.y, tempAngle1) >> 1);
        self->dyna.actor.world.rot.y = tempAngle1 + tempAngle2 + 0xF000;
        self->dyna.actor.speed = 20.0f;
        Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_DARUMA_VANISH);
        BgIkanaDharma_SetupStartCutscene(self);
    } else if (CHECK_FLAG_ALL(self->dyna.actor.flags, ACTOR_FLAG_INSIDE_CULLING_VOLUME) &&
               (play->sFirstHitBgIkanaDharma == NULL) && (self->dyna.actor.xzDistToPlayer < 420.0f)) {
        tempAngle1 = BINANG_SUB(self->dyna.actor.yawTowardsPlayer, player->actor.shape.rot.y);
        tempAngle1 = ABS_ALT(tempAngle1);

        if (tempAngle1 > 0x4000) {
            Collider_UpdateCylinder(&self->dyna.actor, &self->collider);
            CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
        }
    }
}
#endif
}
