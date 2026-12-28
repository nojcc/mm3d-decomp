/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Tubo_Trap/z_en_tubo_trap.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's EffectSsKakera_Spawn,
 * which takes display list 13 of gameplay_dangeon_keep by index where mm passes gameplay_dangeon_keep_DL_018090.
 * EnTuboTrap_Init then makes its model with FUN_001f4fec, index 14.
 * FUN_00463788 is mm's EnTuboTrap_Destroy by the destroy slot of the actor's profile (0x686BD0); MM3D's also calls
 * FUN_004d196c on the model (0x4637B0). */
#include "game/actors/En_Tubo_Trap/z_en_tubo_trap.h"

extern "C" {

#ifdef NON_MATCHING
// 33 words off: the game copies play to a stack slot of its own (sp+0x48) for the loop's EffectSsKakera_Spawn and
// holds i, var, the zero and arg5 in r7, r6, r5, r8 where armcc uses r8, r7, r6, r5; the rest is the same code shifted.
void EnTuboTrap_SpawnEffectsOnLand(EnTuboTrap* self, PlayState* play) {
    f32 rand;
    f32 sin;
    f32 cos;
    Vec3f pos;
    Vec3f velocity;
    s32 arg5;
    s16 var;
    s32 i;
    Vec3f* actorPos = &self->actor.world.pos;

    for (i = 0, var = 0; i < 15; i++, var += 20000) {
        sin = Math_SinS(var);
        cos = Math_CosS(var);
        pos.x = sin * 8.0f;
        pos.y = (Rand_ZeroOne() * 5.0f) + 2.0f;
        pos.z = cos * 8.0f;

        velocity.x = pos.x * 0.23f;
        velocity.y = (Rand_ZeroOne() * 5.0f) + 2.0f;
        velocity.z = pos.z * 0.23f;

        pos.x += actorPos->x;
        pos.y += actorPos->y;
        pos.z += actorPos->z;

        rand = Rand_ZeroOne();
        if (rand < 0.2f) {
            arg5 = 0x60;
        } else if (rand < 0.6f) {
            arg5 = 0x40;
        } else {
            arg5 = 0x20;
        }
        EffectSsKakera_Spawn(play, &pos, &velocity, actorPos, -0xF0, arg5, 0x14, 0, 0,
                             ((Rand_ZeroOne() * 85.0f) + 15.0f), 0, 0, 0x3C, -1, GAMEPLAY_DANGEON_KEEP, 13);
    }

    func_800BBFB0(play, actorPos, 30.0f, 4, 0x14, 0x32, 0);
}
#endif

void EnTuboTrap_Init(Actor* thisx, PlayState* play) {
    EnTuboTrap* self = (EnTuboTrap*)thisx;

    Actor_ProcessInitChain(&self->actor, sEnTuboTrapInitChain);
    self->actor.shape.rot.z = 0;
    self->actor.world.rot.z = 0;
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 1.8f);
    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->actor, &sEnTuboTrapCylinderInit);
    self->actionFunc = EnTuboTrap_Idle;
    FUN_001f4fec(&self->actor, play, &self->model, 14, NULL);
}

#ifdef NON_MATCHING
// 24 off, two words short (65 vs 67). The -10.0f shadow case is predicated (movcc/strcc) where the
// game has its own block, and the two NULL stores are not shared.
void EnTuboTrap_Update(Actor* thisx, PlayState* play) {
    EnTuboTrap* self = (EnTuboTrap*)thisx;

    self->actionFunc(self, play);
    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 12.0f, 10.0f, 20.0f,
                            UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_2 | UPDBGCHECKINFO_FLAG_4 |
                                UPDBGCHECKINFO_FLAG_8 | UPDBGCHECKINFO_FLAG_10);
    Actor_SetFocus(&self->actor, 0.0f);

    if (self->actor.projectedPos.z < 811.0f) {
        if (self->actor.projectedPos.z > 300.0f) {
            self->actor.shape.shadowAlpha = (u8)((811 - (s32)self->actor.projectedPos.z) >> 1);
            self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
        } else if (self->actor.projectedPos.z > -10.0f) {
            self->actor.shape.shadowAlpha = 255;
            self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
        } else {
            self->actor.shape.shadowDraw = NULL;
        }
    } else {
        self->actor.shape.shadowDraw = NULL;
    }

    Collider_UpdateCylinder(&self->actor, &self->collider);
    CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
}
#endif

// 0x4A6730, mm's EnTuboTrap_Draw by the draw slot of the actor's profile (0x686BD0): draws the model with a
// copy of the actor's matrix.
void FUN_004a6730(Actor* thisx, PlayState* play) {
    EnTuboTrap* self = (EnTuboTrap*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (self->model != NULL) {
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 0);
    }
}

void FUN_00463788(Actor* thisx, PlayState* play) {
    EnTuboTrap* self = (EnTuboTrap*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_004d196c(self, &self->model, NULL);
}
}
