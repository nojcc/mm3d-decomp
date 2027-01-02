/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/effects/ovl_Effect_Ss_Kirakira/z_eff_ss_kirakira.c.
 * FUN_00475464 (0x475464), which reads as mm's EffectSsKirakira_Init. `this` is `self`. MM3D's: the three vectors are
 * copied through core registers, which CopyVec3f does; life and the lifespan are 3/2 of the parameters', for 30 frames
 * a second (0x4754C0, 0x4755D4, which takes the low halfword of life); regs[5] says which kind the effect is, where mm
 * keeps the primitive colour's alpha (0x4754E4); update mode 10 takes mode 0's update function (0x475524); a negative
 * scale sets no model but is scaled by 8.8214283 (0x475550 to 0x47557C); and the nine entries of unk_64 get the
 * coordinates D_00623DDC (0x4755FC). */
#include "global.h"
#include "copy_vec3f.h"

#define rRotSpeed regs[0]
#define rYaw regs[1]
#define rPrimColorR regs[2]
#define rPrimColorG regs[3]
#define rPrimColorB regs[4]
#define rKind regs[5]
#define rEnvColorR regs[6]
#define rEnvColorG regs[7]
#define rEnvColorB regs[8]
#define rEnvColorA regs[9]
#define rAlphaStep regs[10]
#define rScale regs[11]
#define rLifespan regs[12]

extern "C" {

// A time in the N64 game's frames, 20 a second, in the 3DS game's 30.
static inline s32 FramesAt30Fps(f32 frames) {
    return frames * 3.0f / 2.0f + 0.5f;
}

u32 FUN_00475464(PlayState* play, u32 index, EffectSs* self, void* initParamsx) {
    EffectSsKirakiraInitParams* initParams = (EffectSsKirakiraInitParams*)initParamsx;
    s32 i;

    CopyVec3f(&self->pos, &initParams->pos);
    CopyVec3f(&self->velocity, &initParams->velocity);
    CopyVec3f(&self->accel, &initParams->accel);

    self->life = FramesAt30Fps(initParams->life);
    self->rKind = 0;

    if (initParams->life < 0) {
        self->life = -self->life;
        self->update = func_80977F28;
        self->rEnvColorA = initParams->scale;
        self->rScale = 0;
    } else {
        if (initParams->updateMode == 0) {
            self->update = FUN_004f2950;
        } else if (initParams->updateMode == 10) {
            self->update = FUN_004f2950;
            self->rKind = 10;
        } else {
            self->update = func_80977E6C;
        }

        self->rEnvColorA = initParams->envColor.a;
        self->rScale = initParams->scale;
        if (self->rScale < 0) {
            self->rKind = 1;
            self->rScale = -self->rScale;
            self->rScale *= 8.8214283f;
        }
    }

    self->draw = FUN_004f25ac;
    self->rRotSpeed = initParams->rotSpeed;
    self->rYaw = initParams->yaw;
    self->rPrimColorR = initParams->primColor.r;
    self->rPrimColorG = initParams->primColor.g;
    self->rPrimColorB = initParams->primColor.b;
    self->rEnvColorR = initParams->envColor.r;
    self->rEnvColorG = initParams->envColor.g;
    self->rEnvColorB = initParams->envColor.b;
    self->rAlphaStep = initParams->alphaStep;
    self->rLifespan = FramesAt30Fps((s16)initParams->life);

    for (i = 0; i < 9; i++) {
        FUN_0021a1d4(self->unk_64[i], D_00623DDC);
    }

    return 1;
}
}
