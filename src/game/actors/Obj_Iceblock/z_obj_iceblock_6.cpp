/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Iceblock/z_obj_iceblock.c.
 * func_80A25D28, with six of mm's functions inlined. `this` is `self`. MM3D tests unk_26E > 10 (0x3131E4), where
 * mm has >= 11. FUN_0048e104, FUN_004c2e20 and FUN_003139c8 are where mm has func_80A25238, func_80A24118 and
 * func_80A25E50, and FUN_004e9810 where it has
 * DynaPoly_EnableCollision (0x313258). */
#include "game/actors/Obj_Iceblock/z_obj_iceblock.h"

extern "C" {

static void func_80A232C4(ObjIceblock* self, s32 arg1) {
    static s16 D_80A26E80[] = { 1, -1, 0, 0 };
    static s16 D_80A26E88[] = { 0, 0, 1, -1 };

    self->unk_276 += D_80A26E80[arg1];
    self->unk_278 += D_80A26E88[arg1];

    if ((arg1 == 0) || (arg1 == 1)) {
        self->unk_264 = &self->dyna.actor.world.pos.x;
        self->unk_268 = self->dyna.actor.home.pos.x + (self->unk_276 * 60);
    } else {
        self->unk_264 = &self->dyna.actor.world.pos.z;
        self->unk_268 = self->dyna.actor.home.pos.z + (self->unk_278 * 60);
    }
    self->unk_26C = arg1;
}

static void func_80A23690(ObjIceblock* self) {
    self->dyna.actor.velocity.y += self->dyna.actor.gravity;
    if (self->dyna.actor.velocity.y < self->dyna.actor.terminalVelocity) {
        self->dyna.actor.velocity.y = self->dyna.actor.terminalVelocity;
    }
    self->dyna.actor.world.pos.y += self->dyna.actor.velocity.y;
}

static void func_80A24A48(ObjIceblock* self, PlayState* play) {
    if (!(self->unk_1B0 & 0x10) && !(self->collider.base.ocFlags1 & OC1_HIT)) {
        FUN_004e9810(play, &play->colCtx.dyna, self->dyna.bgId);
        self->unk_1B0 |= 0x10;
    }
}

static void func_80A252DC(ObjIceblock* self, s32 arg1) {
    s32 phi_v0;
    s32 i;

    if (self->unk_2B0 == 1) {
        phi_v0 = true;
    } else if (self->unk_2B0 == 2) {
        phi_v0 = (self->dyna.pushForce > 0.0f);
    } else {
        phi_v0 = false;
    }

    for (i = 0; i < ARRAY_COUNT(self->unk_26E); i++) {
        if ((arg1 == i) && phi_v0) {
            self->unk_26E[i]++;
        } else if (self->unk_26E[i] > 0) {
            self->unk_26E[i]--;
        }
    }
}

static void func_80A2541C(ObjIceblock* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    player->stateFlags2 &= ~PLAYER_STATE2_10;
    self->dyna.pushForce = 0.0f;
}

static void func_80A25E3C(ObjIceblock* self) {
    self->actionFunc = FUN_003139c8;
}

void func_80A25D28(ObjIceblock* self, PlayState* play) {
    s32 sp34;
    s32 sp30;
    Vec3f sp24;

    func_80A23690(self);
    func_80A23F90(self, play);
    sp30 = FUN_0048e104(self);
    func_80A252DC(self, sp30);
    sp34 = true;
    if (sp30 == -1) {
        sp34 = false;
    } else if (!(self->unk_1B0 & 2) && (self->unk_26E[sp30] > 10)) {
        sp34 = true;
        if (!FUN_004c2e20(self, play, (self->dyna.pushForce > 0.0f) ? 59.9f : 89.9f, &sp24)) {
            func_80A232C4(self, sp30);
            func_80A25E3C(self);
            sp34 = false;
        }
    }

    if (sp34) {
        func_80A2541C(self, play);
    }

    func_80A24A48(self, play);
}
}
