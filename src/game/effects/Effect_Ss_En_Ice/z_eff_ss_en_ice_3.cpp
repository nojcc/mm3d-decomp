/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/effects/ovl_Effect_Ss_En_Ice/z_eff_ss_en_ice.c.
 * EffectSsEnIce_Draw. `this` is `self`. MM3D's: it draws the effect's model with a matrix of its own, whose elements
 * are set one by one, and gives it only the alpha, 8 for each frame left (0x499AB4) where mm has 12. */
#include "global.h"
#include "z3Deffect.h"

extern "C" {

#ifdef NON_MATCHING
// About 56 words off.
#define rLifespan regs[0]
#define rYaw regs[1]
#define rPitch regs[2]
#define rAlphaMode regs[11]
#define rScale regs[12]

void EffectSsEnIce_Draw(PlayState* play, u32 index, EffectSs* self) {
    f32 scale = self->rScale * 0.01f;
    f32 alpha;

    if (self->rAlphaMode != 0) {
        alpha = self->life * 8.0f;
    } else if ((self->rLifespan > 0) && (self->life < (self->rLifespan >> 1))) {
        alpha = (self->life * 2.0f) / self->rLifespan;
        alpha *= 255.0f;
    } else {
        alpha = 255.0f;
    }

    MtxF mtx;

    mtx.mf[0][0] = 1.0f;
    mtx.mf[0][1] = 0.0f;
    mtx.mf[0][2] = 0.0f;
    mtx.mf[0][3] = self->pos.x;
    mtx.mf[1][0] = 0.0f;
    mtx.mf[1][1] = 1.0f;
    mtx.mf[1][2] = 0.0f;
    mtx.mf[1][3] = self->pos.y;
    mtx.mf[2][0] = 0.0f;
    mtx.mf[2][1] = 0.0f;
    mtx.mf[2][2] = 1.0f;
    mtx.mf[2][3] = self->pos.z;

    Mtx_Scale(&mtx, scale, scale, scale);
    Mtx_RotateYSInline(&mtx, self->rYaw, MTXMODE_APPLY);
    Mtx_RotateXS(&mtx, self->rPitch, MTXMODE_APPLY);

    FUN_001fe898(self->unk_68, &mtx);
    FUN_0022a690(self->unk_68, 0, 4, 2, 0.0f, 0.0f, 0.0f, alpha / 255.0f);
    self->unk_68->unk_D0 = 1;
    FUN_0020a898(self->unk_68, 0);
}
#endif
}
