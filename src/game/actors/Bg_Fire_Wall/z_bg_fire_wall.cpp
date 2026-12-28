/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Fire_Wall/z_bg_fire_wall.c. Function bodies unchanged but for `this`, which is `self` in
 * C++ as in zeldaret/oot3d. func_809AC638 inlines func_809AC5C0 and sets the timer to 8 (mm's 5, one and a
 * half times as long, rounded). BgFireWall_Init (NON_MATCHING) makes MM3D's model.
 * FUN_0044d44c is mm's BgFireWall_Destroy by the destroy slot of the actor's profile (0x65CDCC); MM3D's also calls
 * FUN_004d196c on the model (0x44D474).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Bg_Fire_Wall/z_bg_fire_wall.h"

extern "C" {

extern ColliderCylinderInit sBgFireWallCylinderInit;     // 0x65CDF4
extern CollisionCheckInfoInit sBgFireWallColChkInfoInit; // 0x65CDEC

#ifdef NON_MATCHING
// 15 words off: the game calls FUN_001f269c before it loads the model's material animation for SetAnim; armcc loads
// the animation player first and holds it in r5. MM3D's: the texture index is FUN_001f7488(0, 7), the collider's y is
// copied through a core register, and the model is made with FUN_001f4fec (CMB 1) and plays CMAB 0, looped at speed 1.
void BgFireWall_Init(Actor* thisx, PlayState* play) {
    BgFireWall* self = (BgFireWall*)thisx;
    ZARInfo* zarInfo;

    self->unk_14C = self->actor.params;
    self->actor.scale.y = 0.005f;
    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, &self->actor, &sBgFireWallCylinderInit);
    CollisionCheck_SetInfo(&self->actor.colChkInfo, NULL, &sBgFireWallColChkInfoInit);
    self->actor.scale.z = 0.12f;
    self->actor.scale.x = 0.12f;
    self->unk_15C = 0.09f;
    self->unk_20C = 0.1f;
    self->unk_160 = 300.0f;
    self->texIndex = FUN_001f7488(0, 7);
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    CopyF32(&self->collider.dim.pos.y, &self->actor.world.pos.y);
    self->actionFunc = func_809AC638;
    zarInfo = FUN_001f4fec(&self->actor, play, &self->model, 1, NULL);
    self->model->materialAnim->SetAnim(FUN_001f269c(zarInfo, 0));
    self->model->materialAnim->SetLoop(true);
    self->model->materialAnim->SetSpeed(1.0f);
}
#endif

void func_809AC970(BgFireWall* self, PlayState* play) {
    if (Math_StepToF(&self->actor.scale.y, 0.005f, self->unk_20C)) {
        Actor_Kill(&self->actor);
    }
}

void FUN_003371d8(BgFireWall* self, PlayState* play) {
    if (self->timer != 0) {
        self->timer--;
    }
    if (self->timer == 0) {
        self->actionFunc = func_809AC6C0;
    }
}

#ifdef NON_MATCHING
// 14 words off: GET_PLAYER comes from the literal 0x20DC, where the game adds 0x2000 to play and loads at 0xDC.
// The timer is 8 (mm's 5, one and a half times as long, rounded) and func_809AC5C0 is inlined.
static s32 func_809AC5C0(BgFireWall* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Vec3f offset;

    Actor_WorldToActorCoords(&self->actor, &offset, &player->actor.world.pos);
    if ((fabsf(offset.x) < self->unk_160) && (fabsf(offset.z) < (self->unk_160 + 20.0f))) {
        return true;
    }
    return false;
}

void func_809AC638(BgFireWall* self, PlayState* play) {
    if ((self->unk_14C != 0) || func_809AC5C0(self, play)) {
        self->actor.draw = BgFireWall_Draw;
        self->timer = 8;
        self->actionFunc = FUN_003371d8;
    }
}
#endif

void FUN_0044d44c(Actor* thisx, PlayState* play) {
    BgFireWall* self = (BgFireWall*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_004d196c(self, &self->model, NULL);
}
}
