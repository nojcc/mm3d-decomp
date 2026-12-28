/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Water_Effect/z_en_water_effect.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_80A5A534 tests
 * unk_DC4 > 23 where mm's tests unk_DC4 >= 24. MM3D has 25 effects (mm's 50); func_80A599E8 gives the third type's
 * unk_2C.y 0.003f (mm's 0.0018f). FUN_004bd41c (mm's EnWaterEffect_Destroy, which is empty) releases and frees
 * MM3D's models.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Water_Effect/z_en_water_effect.h"

extern "C" {

#ifdef NON_MATCHING
// 22 words off: the game reloads sEnWaterEffectZeroVec for each of the two copies, where armcc loads it once and stores
// the second copy with stm (mm's struct assignments: 26 off, with vldm/ldm).
void func_80A599E8(EnWaterEffect* self, Vec3f* arg1, u8 arg2) {
    s16 i;
    EnWaterEffectStruct* ptr = &self->unk_144[0];

    for (i = 0; i < ARRAY_COUNT(self->unk_144); i++, ptr++) {
        if (ptr->unk_00 == 0) {
            ptr->unk_00 = 4;
            CopyF32(&ptr->unk_04.x, &arg1->x);
            CopyF32(&ptr->unk_04.y, &arg1->y);
            CopyF32(&ptr->unk_04.z, &arg1->z);

            CopyF32(&ptr->unk_1C.x, &sEnWaterEffectZeroVec.x);
            CopyF32(&ptr->unk_1C.y, &sEnWaterEffectZeroVec.y);
            CopyF32(&ptr->unk_1C.z, &sEnWaterEffectZeroVec.z);
            CopyF32(&ptr->unk_10.x, &sEnWaterEffectZeroVec.x);
            CopyF32(&ptr->unk_10.y, &sEnWaterEffectZeroVec.y);
            CopyF32(&ptr->unk_10.z, &sEnWaterEffectZeroVec.z);

            if ((arg2 == 0) || (arg2 == 2)) {
                ptr->unk_1C.y = -1.0f;
            }

            if (arg2 >= 2) {
                if (arg2 == 2) {
                    ptr->unk_10.x = Rand_CenteredFloat(10.0f);
                    ptr->unk_10.y = Rand_ZeroFloat(3.0f) + 5.0f;
                    ptr->unk_10.z = Rand_CenteredFloat(10.0f);
                }
                ptr->unk_2C.z = 0.0017f;
                ptr->unk_2C.x = 0.003f;
                ptr->unk_2C.y = 0.003f;
            } else {
                ptr->unk_2C.z = 0.003f;
                ptr->unk_2C.x = 0.003f;
                ptr->unk_2C.y = 0.003f;
            }
            ptr->unk_38 = 255.0f;
            ptr->unk_28 = Rand_ZeroFloat(0x10000);
            ptr->unk_3C = 255;
            ptr->unk_01 = Rand_ZeroFloat(200.0f);
            ptr->unk_2A = arg2;
            break;
        }
    }
}
#endif

void func_80A5A534(Actor* thisx, PlayState* play) {
    EnWaterEffect* self = (EnWaterEffect*)thisx;
    s32 i;

    if (self->unk_E38 < 1.0f) {
        Actor_Kill(&self->actor);
    }

    self->unk_DC4++;

    if (self->unk_DC4 >= 0) {
        for (i = 1; i < 4; i++) {
            self->unk_DC8[i].z += self->unk_E08[i];
            self->unk_E08[i] += self->unk_E18[i];
            if (self->unk_DC8[i].z <= 0.0f) {
                self->unk_DC8[i].z = 0.0f;
                self->unk_E08[i] = 0.0f;
            }
        }

        Math_ApproachF(&self->unk_DC8[1].y, 20.0f, 1.0f, 0.025f);
        Math_ApproachF(&self->unk_DC8[2].y, 20.0f, 1.0f, 0.075f);
        Math_ApproachF(&self->unk_DC8[3].y, 20.0f, 1.0f, 0.1f);

        if (self->unk_DC4 > 23) {
            Math_ApproachF(&self->unk_DC8[4].y, 2.0f, 0.1f, 0.2f);
            Math_ApproachZeroF(&self->unk_E2C, 1.0f, 26.0f);
            Math_ApproachZeroF(&self->unk_E30, 1.0f, 26.0f);
            Math_ApproachZeroF(&self->unk_E34, 1.0f, 24.0f);
            if (self->unk_DC4 >= 50) {
                Math_ApproachZeroF(&self->unk_E38, 1.0f, 3.75f);
            }
        }
    }
}

// 0x4BD41C, mm's EnWaterEffect_Destroy by the destroy slot of the actor's profile (0x686EBC).
void FUN_004bd41c(Actor* thisx, PlayState* play) {
    EnWaterEffect* self = (EnWaterEffect*)thisx;
    s32 i;

    if (self->unk_8B0 != NULL) {
        FUN_0020b8b8(FUN_001f1398(), self->unk_8B0);
        self->unk_8B0 = NULL;
    }
    if (self->unk_8B4 != NULL) {
        FUN_0020b8b8(FUN_001f1398(), self->unk_8B4);
        self->unk_8B4 = NULL;
    }
    for (i = 0; i < ARRAY_COUNT(self->unk_8BC); i++) {
        func_0048E654(&self->unk_8BC[i]);
    }
    if (self->unk_8B8 != NULL) {
        FUN_0020b8b8(FUN_001f1398(), self->unk_8B8);
        self->unk_8B8 = NULL;
    }
    func_0048E654(&self->unk_920);
    func_0048E654(&self->unk_924);
    func_0048E654(&self->unk_928);
}
}
