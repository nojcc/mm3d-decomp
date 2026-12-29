/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Spinyroll/z_obj_spinyroll.c.
 * FUN_0058f5f0 is mm's func_80A1EB54, with func_80A1DCCC, func_80A1DEB8, func_80A1E694, func_80A1EA10 and
 * func_80A1EC24 inlined. `this` is `self`. MM3D's: a step moves two thirds as far, and the wait is half as long again.
 */
#include "game/actors/Obj_Spinyroll/z_obj_spinyroll.h"

extern "C" {

#ifdef NON_MATCHING
// About 13 words off.
static inline void func_80A1DCCC(ObjSpinyroll* self) {
    f32 phi_f2 = CLAMP_MAX(self->dyna.actor.speed, 3.0f);

    self->unk_4D4 = CLAMP_MIN(phi_f2, self->unk_4D4);
}

static inline s32 func_80A1DEB8(ObjSpinyroll* self) {
    s32 sp30 = self->unk_4A8 ^ 1;
    Vec3f sp24;

    Math_StepToF(&self->dyna.actor.speed, self->unk_4A4, self->unk_4A4 * 0.2f);

    self->dyna.actor.world.pos.x += self->dyna.actor.speed * self->unk_4C4.x * 2.0f / 3.0f;
    self->dyna.actor.world.pos.y += self->dyna.actor.speed * self->unk_4C4.y * 2.0f / 3.0f;
    self->dyna.actor.world.pos.z += self->dyna.actor.speed * self->unk_4C4.z * 2.0f / 3.0f;

    Math_Vec3f_Diff(&self->unk_4AC[sp30], &self->dyna.actor.world.pos, &sp24);

    return Math3D_Vec3fMagnitudeSq(&sp24) < (SQ(self->dyna.actor.speed) + 0.05f * 2.0f / 3.0f);
}

static inline DynaPolyActor* func_80A1E694(ObjSpinyroll* self, PlayState* play) {
    if (self->unk_554 != NULL) {
        return DynaPoly_GetActor(&play->colCtx, self->unk_554->bgId);
    }
    return NULL;
}

static inline void func_80A1EA10(ObjSpinyroll* self) {
    self->actionFunc = FUN_003c13d8;
    self->unk_4E2 = D_80A1F1E4[(self->dyna.actor.params >> 0xA) & 7] * 3.0f * 0.5f + 0.5f;
    self->dyna.actor.speed = 0.0f;
}

static inline void func_80A1EC24(ObjSpinyroll* self) {
    self->actionFunc = FUN_002869a8;
}

void FUN_0058f5f0(ObjSpinyroll* self, PlayState* play) {
    s32 sp24 = func_80A1DEB8(self);

    if (FUN_004711bc(self, play, 1)) {
        if (func_80A1E694(self, play) != NULL) {
            func_80A1DCCC(self);
            self->unk_4DE = 0x7D0;
            func_80A1EC24(self);
        } else {
            func_80A1DE84(self);
            func_80A1DCCC(self);
            self->unk_4DE = 0x7D0;
            func_80A1EA10(self);
        }
    } else if (sp24 != 0) {
        func_80A1DE84(self);
        func_80A1DCCC(self);
        self->unk_4DE = 0x78;
        func_80A1EA10(self);
    }
}
#endif
}
