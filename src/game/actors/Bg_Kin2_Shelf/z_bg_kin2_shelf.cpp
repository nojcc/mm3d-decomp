/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Kin2_Shelf/z_bg_kin2_shelf.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * NA_SE_SY_TRE_BOX_APPEAR is MM3D's id, and func_80B704B4 scales its step by 2.0f / 3.0f for 30 frames a second.
 * D_80B70750 and D_80B70758 are not from C yet (externs). func_80B704B4 does not match yet (NON_MATCHING).
 * func_80B700A8 is in z_bg_kin2_shelf_2.cpp: the game calls it out of line, where armcc would inline it here. */
#include "game/actors/Bg_Kin2_Shelf/z_bg_kin2_shelf.h"

extern "C" {

void func_80B70230(BgKin2Shelf* self, PlayState* play) {
    f32 phi_f20;
    s32 sp40 = BGKIN2SHELF_GET_1(&self->dyna.actor);
    f32 phi_f2;
    s32 pad;
    s16 sp36 = BINANG_ADD(self->dyna.actor.shape.rot.y, 0x4000);

    if ((BGKIN2SHELF_GET_1(&self->dyna.actor)) == 0) {
        phi_f2 = (Math_SinS(self->unk_160 * 0x8000) * 0.012f) + 0.014f;
    } else {
        phi_f2 = (Math_SinS(self->unk_160 * 0x8000) * 0.003f) + 0.009f;
    }
    self->unk_160 += phi_f2;

    if (self->unk_160 >= 1.0f) {
        Player* player = GET_PLAYER(play);

        self->unk_160 = 1.0f;
        player->stateFlags2 &= ~PLAYER_STATE2_10;
        self->dyna.pushForce = 0.0f;

        if (self->unk_164 & 8) {
            self->unk_166--;
        } else {
            self->unk_166++;
        }

        phi_f20 = self->unk_166;

        self->dyna.actor.world.pos.x = ((Math_SinS(sp36) * phi_f20) * D_80B70750[sp40]) + self->dyna.actor.home.pos.x;
        self->dyna.actor.world.pos.z = ((Math_CosS(sp36) * phi_f20) * D_80B70750[sp40]) + self->dyna.actor.home.pos.z;

        if (self->unk_166 != 0) {
            Audio_PlaySfx(NA_SE_SY_TRE_BOX_APPEAR);
        }
        func_80B700A8(self);
    } else {
        if (self->unk_164 & 8) {
            phi_f20 = self->unk_166 - self->unk_160;
        } else {
            phi_f20 = self->unk_166 + self->unk_160;
        }
        self->dyna.actor.world.pos.x = ((Math_SinS(sp36) * phi_f20) * D_80B70750[sp40]) + self->dyna.actor.home.pos.x;
        self->dyna.actor.world.pos.z = ((Math_CosS(sp36) * phi_f20) * D_80B70750[sp40]) + self->dyna.actor.home.pos.z;
    }
}

#ifdef NON_MATCHING
// 2 words off: in the step's multiply-add the game accumulates into the register it loaded 0.022f into and multiplies
// by the copy; armcc does the reverse. The other operand orders give the same.
void func_80B704B4(BgKin2Shelf* self, PlayState* play) {
    f32 temp_f20;
    s32 sp40 = BGKIN2SHELF_GET_1(&self->dyna.actor);
    f32 phi_f20;
    s32 pad;
    s16 sp36 = self->dyna.actor.shape.rot.y;

    self->unk_160 += ((Math_SinS(self->unk_160 * 0x8000) * 0.022f) + 0.022f) * 2.0f / 3.0f;

    if (self->unk_160 >= 1.0f) {
        Player* player = GET_PLAYER(play);

        self->unk_160 = 1.0f;
        player->stateFlags2 &= ~PLAYER_STATE2_10;
        self->dyna.pushForce = 0.0f;

        if (self->unk_164 & 4) {
            self->unk_167--;
        } else {
            self->unk_167++;
        }

        temp_f20 = self->unk_167;
        self->dyna.actor.world.pos.x = ((Math_SinS(sp36) * temp_f20) * D_80B70758[sp40]) + self->dyna.actor.home.pos.x;
        self->dyna.actor.world.pos.z = ((Math_CosS(sp36) * temp_f20) * D_80B70758[sp40]) + self->dyna.actor.home.pos.z;

        if (self->unk_167 != 0) {
            Audio_PlaySfx(NA_SE_SY_TRE_BOX_APPEAR);
        }
        func_80B700A8(self);
    } else {
        if (self->unk_164 & 4) {
            temp_f20 = self->unk_167 - self->unk_160;
        } else {
            temp_f20 = self->unk_167 + self->unk_160;
        }
        self->dyna.actor.world.pos.x = ((Math_SinS(sp36) * temp_f20) * D_80B70758[sp40]) + self->dyna.actor.home.pos.x;
        self->dyna.actor.world.pos.z = ((Math_CosS(sp36) * temp_f20) * D_80B70758[sp40]) + self->dyna.actor.home.pos.z;
    }
}
#endif
}
