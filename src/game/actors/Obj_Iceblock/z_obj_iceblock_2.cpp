/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Iceblock/z_obj_iceblock.c:
 * func_80A24954 and func_80A25C70. MM3D has func_80A25C70 call FUN_0048e104 (mm's func_80A25238, z_obj_iceblock.cpp)
 * out of line and inline func_80A24954, which func_80A25BBC calls out of line; armcc does both only with the two in a
 * unit of their own. Bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - func_80A24954's inlined func_80A25404 clears unk_26E with memset (armcc's __ARM_common_memclr4_8) where mm zeroes
 *   [1], [2], [3] and [0] in turn.
 * - func_80A25C70 first stops the push as func_80A25BBC does (FUN_0048e104, then func_80A2541C). */
#include "game/actors/Obj_Iceblock/z_obj_iceblock.h"

extern "C" {

static void func_80A25404(ObjIceblock* self) {
    memset(self->unk_26E, 0, sizeof(self->unk_26E));
}

static void func_80A25CF4(ObjIceblock* self) {
    func_80A25404(self);
    self->actionFunc = func_80A25D28;
}

static void func_80A25FA0(ObjIceblock* self) {
    func_80A25404(self);
    self->actionFunc = func_80A25FD4;
}

static void func_80A262BC(ObjIceblock* self) {
    self->actionFunc = func_80A262EC;
    self->dyna.actor.velocity.y *= 0.7f;
    self->stateTimer = -1;
}

s32 func_80A24954(ObjIceblock* self, PlayState* play) {
    s32 pad[2];
    s8 sp27 = self->unk_2B0;
    f32 temp = (self->dyna.actor.scale.y * 600.0f) - 90.0f;

    if ((self->unk_244 > BGCHECK_Y_MIN + 1) && (temp < (self->unk_244 - self->dyna.actor.world.pos.y))) {
        func_80A262BC(self);
        self->unk_2B0 = 3;
    } else if (self->unk_1B0 & 4) {
        if (SurfaceType_GetFloorType(&play->colCtx, self->dyna.actor.floorPoly, self->dyna.actor.floorBgId) ==
            FLOOR_TYPE_5) {
            func_80A25FA0(self);
            self->unk_2B0 = 2;
        } else {
            func_80A25CF4(self);
            self->unk_2B0 = 1;
        }
    }
    return sp27 != self->unk_2B0;
}

static void func_80A2541C(ObjIceblock* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    player->stateFlags2 &= ~PLAYER_STATE2_10;
    self->dyna.pushForce = 0.0f;
}

void func_80A25C70(ObjIceblock* self, PlayState* play) {
    if (FUN_0048e104(self) != -1) {
        func_80A2541C(self, play);
    }
    if (Math_StepToF(&self->dyna.actor.world.pos.y, self->dyna.actor.floorHeight - 0.1f, 14.0f)) {
        func_80A23F90(self, play);
        func_80A24954(self, play);
    }
}
}
