/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Comb/z_obj_comb.c.
 * func_8098DC60, with func_8098CEAC inlined. `this` is `self`. MM3D's: the masks of the attacks (0x527938, 0x527B44),
 * the waits of 30 and 12 frames (0x527B98, 0x527BD8) and of 40 to 79 (0x527BE4), and CopyF32 for the two parts of the
 * place the game copies through core registers (0x527AE0, 0x527B00). */
#include "game/actors/Obj_Comb/z_obj_comb.h"

extern "C" {

#ifdef NON_MATCHING
#define OBJECT_COMB 0x1B9
#define NA_SE_EN_STALGOLD_ROLL 0x1000642

// About 113 words off.
static void func_8098CEAC(ObjComb* self, PlayState* play) {
    Vec3f spDC;
    Vec3f spD0;
    Vec3f spC4;
    s32 i;
    f32 temp_f20;
    s16 temp_s2 = 0;
    s16 temp_f10;
    s32 phi_s0;
    s32 phi_v0;
    s32 phi_s1;

    for (i = 0; i < 31; i++) {
        temp_s2 += 0x4E20;
        temp_f20 = Rand_ZeroOne() * 10.0f;

        spDC.x = Math_SinS(temp_s2) * temp_f20;
        spDC.y = (i - 15) * 0.7f;
        spDC.z = Math_CosS(temp_s2) * temp_f20;

        FUN_001ee1dc(&spDC, &self->actor.world.pos, &spD0);

        spC4.x = (Rand_ZeroOne() - 0.5f) + (spDC.x * 0.5f);
        spC4.y = (Rand_ZeroOne() - 0.5f) + (spDC.y * 0.6f);
        spC4.z = (Rand_ZeroOne() - 0.5f) + (spDC.z * 0.5f);

        temp_f10 = (Rand_ZeroOne() * 72.0f) + 25.0f;

        if (temp_f10 < 40) {
            phi_s0 = -200;
            phi_s1 = 40;
        } else if (temp_f10 < 70) {
            phi_s0 = -280;
            phi_s1 = 30;
        } else {
            phi_s0 = -340;
            phi_s1 = 20;
        }

        temp_f20 = Rand_ZeroOne();
        if (temp_f20 < 0.1f) {
            phi_v0 = 0x60;
        } else if (temp_f20 < 0.8f) {
            phi_v0 = 0x40;
        } else {
            phi_v0 = 0x20;
        }
        EffectSsKakera_Spawn(play, &spD0, &spC4, &spD0, phi_s0, phi_v0, phi_s1, 4, 0, temp_f10, 0, 0, 60, -1,
                             OBJECT_COMB, 0);
    }

    CopyF32(&spD0.x, &self->actor.world.pos.x);
    spD0.y = self->actor.world.pos.y - 10.0f;
    CopyF32(&spD0.z, &self->actor.world.pos.z);

    func_800BBFB0(play, &spD0, 40.0f, 6, 70, 60, 1);
}

void func_8098DC60(ObjComb* self, PlayState* play) {
    self->unk_1AA += self->unk_1AC;
    if (self->unk_1B3) {
        self->collider.base.acFlags &= ~AC_HIT;
    }

    self->unk_1A8 -= 0x32;
    if (self->unk_1A8 < 0) {
        self->unk_1A8 = 0;
    }

    if (self->unk_1B3) {
        if (self->collider.elements[0].base.acHitElem->atDmgInfo.dmgFlags & 0x0182C20C) {
            func_8098CEAC(self, play);
            func_8098DA74(self, play);
            Actor_Kill(&self->actor);
        } else {
            s32 dmgFlags = self->collider.elements[0].base.acHitElem->atDmgInfo.dmgFlags;

            if (dmgFlags & 0x138B0) {
                self->unk_1A8 = 0xDAC;
                self->unk_1AC = 0x36B0;
            } else {
                self->unk_1A8 = 0x5DC;
                self->unk_1AC = 0x2EE0;
            }

            if ((self->unk_1B2 <= 0) && (dmgFlags & 0x138B0)) {
                if (self->unk_1B5 == 0) {
                    self->unk_1B5 = 1;
                    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
                }
                self->unk_1B2 = 30;
            }
        }
    } else {
        if (self->unk_1B8 >= 0) {
            if (self->unk_1B8 == 0) {
                Actor_PlaySfx(&self->actor, NA_SE_EN_STALGOLD_ROLL);
                if (Rand_ZeroOne() < 0.1f) {
                    self->unk_1B8 = FUN_001f7488(40, 40);
                } else {
                    self->unk_1B8 = 12;
                }
            } else {
                self->unk_1B8--;
            }
        }
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }

    if (self->actor.update != NULL) {
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    }

    self->actor.shape.rot.x = (s32)(Math_SinS(self->unk_1AA) * self->unk_1A8) + self->actor.home.rot.x;
}
#endif
}
