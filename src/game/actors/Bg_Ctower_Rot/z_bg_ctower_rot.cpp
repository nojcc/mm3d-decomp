/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ctower_Rot/z_bg_ctower_rot.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's order of the
 * products: BgCtowerRot_DoorClose multiplies timer by the sine and cosine where mm multiplies them by timer.
 * BgCtowerRot_DoorIdle passes 1 as CutsceneManager_Queue's second argument.
 * BgCtowerRot_Init (NON_MATCHING) makes the model with FUN_001f4fec from a local table of model indices (mm's sDLists),
 * declared after DynaPolyActor_Init where the game builds it, and loads the meshes with FUN_00334434 (indices 0, 2
 * and 3) where mm passes the collision headers.
 * FUN_004730a4 is mm's BgCtowerRot_Destroy; MM3D also frees the model at +0x218 (FUN_004d196c, 0x4730D0). */
#include "game/actors/Bg_Ctower_Rot/z_bg_ctower_rot.h"

extern "C" {

static InitChainEntry sInitChain[] = {
    ICHAIN_VEC3F_DIV1000(scale, 100, ICHAIN_STOP),
};

void BgCtowerRot_DoorClose(BgCtowerRot* self, PlayState* play) {
    if (!Math_SmoothStepToF(&self->timer, 0.0f, 0.1f, 15.0f, 0.1f)) {
        if (self->dyna.actor.params == BGCTOWERROT_STONE_DOOR_MAIN) {
            Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_STONEDOOR_STOP);
            CutsceneManager_Stop(self->dyna.actor.csId);
        }
        self->actionFunc = BgCtowerRot_DoorDoNothing;
    } else if (self->dyna.actor.params == BGCTOWERROT_STONE_DOOR_MAIN) {
        Actor_PlaySfx_Flagged(&self->dyna.actor, NA_SE_EV_STONE_STATUE_OPEN);
    }
    self->dyna.actor.world.pos.x =
        self->dyna.actor.home.pos.x + (self->timer * Math_SinS(self->dyna.actor.world.rot.y));
    self->dyna.actor.world.pos.z =
        self->dyna.actor.home.pos.z + (self->timer * Math_CosS(self->dyna.actor.world.rot.y));
}

void BgCtowerRot_DoorIdle(BgCtowerRot* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Vec3f offset;

    Actor_WorldToActorCoords(&self->dyna.actor, &offset, &player->actor.world.pos);
    if (offset.z > 30.0f) {
        self->unk160 = 0.0f;
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
        self->actionFunc = BgCtowerRot_SetupDoorClose;
    }
}

#ifdef NON_MATCHING
// 8 words off, scheduling only: the game stores world.pos.x before loading world.rot.y for Math_CosS, and world.pos.z
// before timer; armcc swaps both pairs.
void BgCtowerRot_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    BgCtowerRot* self = (BgCtowerRot*)thisx;
    Player* player;
    Vec3f offset;

    Actor_ProcessInitChain(&self->dyna.actor, sInitChain);
    DynaPolyActor_Init(&self->dyna, DYNA_TRANSFORM_POS);
    s32 models[] = { 2, 7, 8 };
    FUN_001f4fec(&self->dyna.actor, play, &self->model, models[self->dyna.actor.params], 0);
    if (self->dyna.actor.params == BGCTOWERROT_CORRIDOR) {
        DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 0));
        self->actionFunc = BgCtowerRot_CorridorRotate;
        return;
    }

    player = GET_PLAYER(play);
    if (self->dyna.actor.params == BGCTOWERROT_STONE_DOOR_MAIN) {
        DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 2));
        self->dyna.actor.world.rot.y = self->dyna.actor.shape.rot.y + 0x4000;
    } else {
        DynaPolyActor_LoadMesh(play, &self->dyna, (CollisionHeader*)FUN_00334434(&self->dyna.actor, play, 3));
        self->dyna.actor.world.rot.y = self->dyna.actor.shape.rot.y - 0x4000;
    }
    Actor_WorldToActorCoords(&self->dyna.actor, &offset, &player->actor.world.pos);
    if (offset.z < 0.0f) {
        self->dyna.actor.world.pos.x = self->dyna.actor.home.pos.x + (Math_SinS(self->dyna.actor.world.rot.y) * 80.0f);
        self->dyna.actor.world.pos.z = self->dyna.actor.home.pos.z + (Math_CosS(self->dyna.actor.world.rot.y) * 80.0f);
        self->timer = 80.0f;
        self->actionFunc = BgCtowerRot_DoorIdle;
    } else {
        self->actionFunc = BgCtowerRot_DoorDoNothing;
    }
}
#endif

void FUN_004730a4(Actor* thisx, PlayState* play) {
    BgCtowerRot* self = (BgCtowerRot*)thisx;

    DynaPoly_DeleteBgActor(play, &play->colCtx.dyna, self->dyna.bgId);
    FUN_004d196c(self, &self->model, NULL);
}
}
