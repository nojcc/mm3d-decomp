/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/effects/ovl_Effect_Ss_Lightning/z_eff_ss_lightning.c and .h. EffectSsLightning_Init. `this` is `self`.
 * The position is copied through core registers (CopyVec3f). */
#include "global.h"
#include "copy_vec3f.h"
#include "unk_168600.h"

#define rPrimColorR regs[0]
#define rPrimColorG regs[1]
#define rPrimColorB regs[2]
#define rPrimColorA regs[3]
#define rEnvColorR regs[4]
#define rEnvColorG regs[5]
#define rEnvColorB regs[6]
#define rEnvColorA regs[7]
#define rNumBolts regs[8]
#define rScale regs[9]
#define rYaw regs[10]
#define rLifespan regs[11]

extern "C" {

// FUN_00476f8c (0x476F8C): where mm has EffectSsLightning_Init. MM3D stores no display list, stores the life in
// regs[12] as well (0x477028), and in place of mm's texture addresses gives its drawer the positions (0x477034), the
// texture coordinates (0x47703C) and a colour (0x477048-0x47706C).
u32 FUN_00476f8c(PlayState* play, u32 index, EffectSs* self, void* initParamsx) {
    EffectSsLightningInitParams* initParams = (EffectSsLightningInitParams*)initParamsx;
    Color_RGBAf color;

    CopyVec3f(&self->pos, &initParams->pos);
    self->life = initParams->life;
    self->draw = FUN_004f3a48;
    self->update = FUN_004f3d60;
    self->rPrimColorR = initParams->primColor.r;
    self->rPrimColorG = initParams->primColor.g;
    self->rPrimColorB = initParams->primColor.b;
    self->rPrimColorA = initParams->primColor.a;
    self->rEnvColorR = initParams->envColor.r;
    self->rEnvColorG = initParams->envColor.g;
    self->rEnvColorB = initParams->envColor.b;
    self->rEnvColorA = initParams->envColor.a;
    self->rNumBolts = initParams->numBolts;
    self->rScale = initParams->scale;
    self->rYaw = initParams->yaw;
    self->rLifespan = initParams->life;
    self->regs[12] = initParams->life;

    FUN_0020af3c(self->unk_60, DAT_00798a38);
    FUN_0021a1d4(self->unk_60, DAT_00623e4c);
    SetColor(&color, 200.0f / 255.0f, 1.0f, 1.0f, 1.0f);
    FUN_0020af68(self->unk_60, 1, &color);

    return 1;
}
}
