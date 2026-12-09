/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fish/z_en_fish.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_8091D660 is
 * static (MM3D inlines it) and changes animation 21 by index, and the swim timer comes from FUN_001f7488, MM3D's
 * frame-scaled Rand_S16Offset. func_8091D630, func_8091DEE4 and func_8091E5EC are static (MM3D inlines them);
 * func_8091DEE4's D_8091FACC is placed at its address (symbols/data.csv), with func_8091E128 NON_MATCHING context for
 * it. func_8091E128 waits for unk_240 < 6 (mm's 4) and clamps playSpeed in one store.
 * Not ported: EnFish_Init, which builds the skeleton's model through its virtual calls, and with it sJntSphInit,
 * sJntSphElementsInit and sInitChain (0x682A6C, 0x682A30, 0x682A7C); D_8091FADC and D_8091FAE8 (0x682A88, 0x682A94),
 * which follow those in the file's data, are left out with them. */
#include "game/actors/En_Fish/z_en_fish.h"

extern "C" {

static void func_8091D660(EnFish* self) {
    FUN_0046bf8c(&self->skelAnime, ENFISH_ANIM_SWIM, 1.0f, 0.0f, FUN_00240c0c(&self->skelAnime, ENFISH_ANIM_SWIM),
                 ANIMMODE_LOOP_INTERP, 2.0f);
}

static f32 func_8091D630(Vec3f* arg0, Vec3f* arg1) {
    return SQ(arg0->x - arg1->x) + SQ(arg0->z - arg1->z);
}

static void func_8091DEE4(EnFish* self) {
    static s16 D_8091FACC[] = { 85, 60, 45 };

    self->actor.gravity = 0.0f;
    self->actor.terminalVelocity = 0.0f;
    self->unk_240 = FUN_001f7488(5, D_8091FACC[self->unk_278]);
    self->updBgCheckInfoFlags = 0;
    self->unk_26E = 400;
    self->unk_272 = 400;
    self->unk_268 = 0;
    self->unk_26C = 0;
    func_8091D660(self);
    self->unk_24C = 0.0f;
    self->unkFunc = func_8091DF68;
}

static void func_8091E5EC(EnFish* self) {
    self->actor.gravity = 0.0f;
    self->actor.terminalVelocity = 0.0f;
    self->unk_26E = 400;
    self->unk_272 = 400;
    self->unk_268 = 0;
    self->unk_26C = 0;
    func_8091D660(self);
    self->unk_240 = FUN_001f7488(10, 30);
    self->updBgCheckInfoFlags = 0;
    self->unkFunc = func_8091E658;
}

#ifdef NON_MATCHING
// Context: places D_8091FACC. About 40 words off and 1 long: armcc reloads actor.child after the unk_270 store where
// the game keeps it, stores playSpeed through a skelAnime+0x3C base, and swaps the registers of the z difference.
void func_8091E128(Actor* thisx, PlayState* play) {
    s32 pad;
    EnFish* self = (EnFish*)thisx;

    func_8091DD48(self);
    Math_SmoothStepToF(&thisx->speed, 1.8f, 0.08f, 0.4f, 0.0f);

    if ((func_8091D630(&thisx->world.pos, &thisx->home.pos) > SQ(80.0f)) || (self->unk_240 < 6)) {
        self->unk_270 = self->unk_264;
        self->unk_26A = Math_Vec3f_Yaw(&thisx->world.pos, &thisx->home.pos);
        self->unk_24C = 1.0f;
    } else if ((thisx->child != NULL) && (thisx != thisx->child)) {
        self->unk_270 = self->unk_264;
        self->unk_26A = Math_Vec3f_Yaw(&thisx->world.pos, &thisx->child->world.pos);
        self->unk_24C = 1.2f;
    } else {
        self->unk_270 >>= 2;
        self->unk_24C = 0.0f;
    }

    self->skelAnime.playSpeed = ((thisx->speed * 1.5f) + 0.8f > 4.0f) ? 4.0f : (thisx->speed * 1.5f) + 0.8f;

    if (self->unk_240 <= 0) {
        func_8091DEE4(self);
    } else if (thisx == thisx->child) {
        func_8091E5EC(self);
    } else if ((thisx->xzDistToPlayer < 60.0f) || (self->unk_276 > 0)) {
        func_8091E2E0(self);
    }
}
#endif

void func_8091E070(EnFish* self) {
    static s16 D_8091FAD4[] = { 20, 30, 40 };
    s16 phi_a1;

    self->actor.gravity = 0.0f;
    self->actor.terminalVelocity = 0.0f;

    if ((Rand_Next() % 4) == 0) {
        if (((Rand_Next() % 8) == 0) && (self->unk_278 != 0)) {
            phi_a1 = 80;
        } else {
            phi_a1 = 45;
        }
    } else {
        phi_a1 = D_8091FAD4[self->unk_278];
    }
    self->unk_240 = FUN_001f7488(15, phi_a1);
    self->updBgCheckInfoFlags = 0;
    self->unk_26E = 400;
    self->unk_272 = 400;
    self->unk_26C = 0;
    func_8091D660(self);
    self->unkFunc = func_8091E128;
}

void func_8091E2E0(EnFish* self) {
    self->actor.gravity = 0.0f;
    self->actor.terminalVelocity = 0.0f;
    self->unk_240 = FUN_001f7488(10, 40);
    self->updBgCheckInfoFlags = 0;
    self->unk_26E = 400;
    self->unk_272 = 400;
    self->unk_268 = 0;
    self->unk_26C = 0;
    func_8091D660(self);
    self->unkFunc = func_8091E34C;
}
}
