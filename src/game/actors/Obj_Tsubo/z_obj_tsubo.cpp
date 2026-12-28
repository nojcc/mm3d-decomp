/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Tsubo/z_obj_tsubo.c. Function bodies unchanged but for `this`, which is `self` in C++ as
 * in zeldaret/oot3d.
 * FUN_003dc0a8 (mm's ObjTsubo_Destroy) also frees MM3D's model (0x3DC0C0). */
#include "game/actors/Obj_Tsubo/z_obj_tsubo.h"

extern "C" {

void func_809289B4(ObjTsubo* self) {
    self->actor.draw = ObjTsubo_Draw;
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->unk_258 = false;
    self->actionFunc = func_809289E4;
}

#ifdef NON_MATCHING
// func_80927818 with func_809275C0, ObjTsubo_SpawnBoes and ObjTsubo_SpawnGoldSkulltula, which it inlines: 15 words off,
// registers only. MM3D keeps play in r8 and the actor context in r7 where this has them in r5 and r8. MM3D's Gold
// Skulltula chest flag is 6 bits, mm's 8.
static bool func_809275C0(ObjTsubo* self, PlayState* play) {
    s32 chestFlag = -1;
    s32 skulltulaParams = (OBJ_TSUBO_P001F(&self->actor) << 2) | 0xFF01;

    if (ENSW_GETS_3(skulltulaParams)) {
        chestFlag = ENSW_GETS_3FC(skulltulaParams);
    }

    return (chestFlag < 0) == true || !Flags_GetTreasure(play, chestFlag);
}

static void ObjTsubo_SpawnBoes(ObjTsubo* self, PlayState* play, s32 arg2) {
    Actor_Spawn(&play->actorCtx, play, ACTOR_EN_MKK, self->actor.world.pos.x, self->actor.world.pos.y,
                self->actor.world.pos.z, 0, 0, 0, 2, 1);
}

static void ObjTsubo_SpawnGoldSkulltula(ObjTsubo* self, PlayState* play, s32 arg2) {
    Actor* child;
    s32 params;

    if (func_809275C0(self, play)) {
        params = (OBJ_TSUBO_P001F(&self->actor) << 2) | 0xFF01;
        child = Actor_Spawn(&play->actorCtx, play, ACTOR_EN_SW, self->actor.world.pos.x, self->actor.world.pos.y,
                            self->actor.world.pos.z, 0, Rand_Next() >> 0x10, 0, params, 1);
        if (child != NULL) {
            child->parent = &self->actor;
            child->velocity.y = 0.0f;
            child->speed = 0.0f;
        }
    }
}

void func_80927818(ObjTsubo* self, PlayState* play, s32 arg2) {
    if (OBJ_TSUBO_ZROT(&self->actor) == 1) {
        ObjTsubo_SpawnBoes(self, play, arg2);
    } else if (OBJ_TSUBO_ZROT(&self->actor) == 2) {
        ObjTsubo_SpawnGoldSkulltula(self, play, arg2);
    }
}
#endif

void FUN_003dc0a8(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    ObjTsubo* self = (ObjTsubo*)thisx;

    Collider_DestroyCylinder(play, &self->cylinderCollider);
    FUN_004d196c(self, &self->model, NULL);
}
}
