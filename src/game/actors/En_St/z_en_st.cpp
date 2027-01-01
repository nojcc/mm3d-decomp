/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_St/z_en_st.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_808A576C's
 * effect timers are 1.5 times mm's (the random ones rounded, x * 3.0f / 2.0f + 0.5f; the frozen one 120, mm's 80);
 * func_808A52A8's dust velocity is (0, 0.7, 2) (mm (0, 1, 4)) and its scale and step 60 and 30 (mm 100 and 40).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * EnSt_Init: when params & 0x3F is 0x3F and params & 0x7E00 is set, the switch is
 * ((params >> 9) & 0x3F) + 0x3F; mm uses params & 0x3F only. The object is GAMEPLAY_KEEP.
 * func_808A701C (0x51E3DC): MM3D first counts unk_30E down and returns while it is set (0x51E3F0); while the body
 * parts burn out, material constant 4 and the scale follow unk_318 / 15 (0x51E5F8 to 0x51E650); the timer after
 * func_808A576C is 15 (mm 10, 20 fps to 30 fps). The count of burnt-out parts is zeroed just before its loop
 * (0x51E444; mm at its declaration).
 */
#include "game/actors/En_St/z_en_st.h"

extern "C" {

#ifdef NON_MATCHING
// 15 words off, two short. The (params & 0x3F) == 0x3F path is predicated (lslne, add with lsr); the game
// branches through a separate lsl, lsr and add, and keeps params in r0. The object slot stays in r0.
void EnSt_Init(Actor* thisx, PlayState* play) {
    EnSt* self = (EnSt*)thisx;
    s32 flag;
    s16 params;

    self->objectSlot = Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP);
    params = self->actor.params;
    if (((params & 0x3F) == 0x3F) && (params & 0x7E00)) {
        flag = ((params >> 9) & 0x3F) + 0x3F;
    } else {
        flag = params & 0x3F;
    }
    if (((flag != 0x3F) && Flags_GetSwitch(play, flag)) || (self->objectSlot < 0)) {
        Actor_Kill(&self->actor);
        return;
    }
    self->actionFunc = func_808A6A78;
}
#endif

#ifdef NON_MATCHING
// 25 words off: the float constants' registers (the game keeps 0.5f in s18 and 10.0f in s16, armcc the other way
// round) and 0x1555, which the game loads from the pool where armcc derives it from the % 12 reciprocal.
s32 func_808A576C(EnSt* self) {
    s32 i;
    s16 phi_s2 = (s16)(TRUNCF_BINANG(Rand_ZeroOne() * 1000.0f) % 12) * 0x1555;

    for (i = 0; i < ENST_BODYPART_MAX; i++, phi_s2 += 0x1555) {
        if (self->drawDmgEffType != ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
            self->unk_31C[i] = ((Rand_ZeroOne() * 16.0f) + 8.0f) * 3.0f / 2.0f + 0.5f;
        } else {
            self->unk_31C[i] = 120;
        }
        self->unk_334[i] = self->unk_31C[i];
        self->drawDmgEffFrozenSteamScales[i] = 0.90000004f;

        if ((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FIRE) || (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_BLUE_FIRE)) {
            self->bodyPartsPos[i].y = ((Rand_ZeroOne() - 0.5f) * 40.0f) - 10.0f;
        } else {
            self->bodyPartsPos[i].y = ((Rand_ZeroOne() - 0.5f) * 30.0f) + 10.0f;
        }

        self->bodyPartsPos[i].x = Math_SinS(phi_s2) * 18.0f;
        self->bodyPartsPos[i].z = Math_CosS(phi_s2) * 18.0f;
    }

    self->unk_31A = 1;
    return false;
}
#endif

#ifdef NON_MATCHING
// 19 words off: the game reaches sPrimColor as sEnvColor - 4 (function statics, one literal), which needs the unit's
// .data from C; and armcc gives the float constants other VFP registers.
void func_808A52A8(EnSt* self, PlayState* play) {
    s32 pad;
    Vec3f velocity;
    Vec3f accel;
    Vec3f pos;
    Vec3f sp94;
    s32 i;
    s16 temp_s0 = (Rand_ZeroOne() - 0.5f) * 0x10000;
    s32 rand;

    CopyF32(&pos.y, &self->actor.floorHeight);

    for (i = 0; i < 8; i++, temp_s0 += 0x1FFE) {
        rand = (Rand_ZeroOne() * 4.0f) + 8.0f;

        sp94.x = 0.0f;
        sp94.y = (Rand_ZeroOne() * 0.2f) + 0.1f;
        sp94.z = Rand_ZeroOne() + 1.0f;

        Lib_Vec3f_TranslateAndRotateY(&gZeroVec3f, temp_s0, &sp94, &accel);

        sp94.x = 0.0f;
        sp94.y = 0.7f;
        sp94.z = 2.0f;

        Lib_Vec3f_TranslateAndRotateY(&gZeroVec3f, temp_s0, &sp94, &velocity);

        pos.x = self->actor.world.pos.x + (2.0f * velocity.x);
        pos.z = self->actor.world.pos.z + (2.0f * velocity.z);
        func_800B0EB0(play, &pos, &velocity, &accel, &D_808A6E5C, &D_808A6E60, 60, 30, rand);
    }
}
#endif

void func_808A701C(EnSt* self, PlayState* play) {
    s32 i;

    if (self->unk_30E != 0) {
        self->unk_30E--;
        return;
    }

    if (self->unk_18C & 0x40) {
        s32 bodyPartsCount;
        f32 temp;

        if (DECR(self->unk_318) == 0) {
            self->unk_18C |= 0x20;
        }

        bodyPartsCount = 0;
        for (i = 0; i < ENST_BODYPART_MAX; i++) {
            if (DECR(self->unk_31C[i]) == 0) {
                bodyPartsCount++;
            }
        }

        temp = self->unk_318 * (1.0f / 15.0f);
        FUN_001e4d54(FUN_001f26c8(self->skelAnime.model), 4);
        FUN_005e7cdc(FUN_001f26c8(self->skelAnime.model), 4, 0.0f, 0.0f, 0.0f, temp);
        Actor_SetScale(&self->actor, temp * 0.04f);

        if (bodyPartsCount == ENST_BODYPART_MAX) {
            Item_DropCollectibleRandom(play, NULL, &self->actor.world.pos, 0);
            Actor_Kill(&self->actor);
        }
    } else if (DECR(self->unk_318) == 0) {
        self->unk_18C |= 0x40;
        if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_BLUE_FIRE) {
            func_808A576C(self);
            self->unk_318 = 15;
        }
    }
}
}
