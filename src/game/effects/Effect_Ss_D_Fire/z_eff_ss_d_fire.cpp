/* armcc 5.04 b82 matched TU. NON_MATCHING: see EffectSsDFire_Update. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/effects/ovl_Effect_Ss_D_Fire/z_eff_ss_d_fire.c. EffectSsDFire_Update.
 * `this` is `self`.
 * MM3D's: the texture index wraps at 16, both steps use the 30fps step, and the object check is inlined
 * for object 10 (OBJECT_DODONGO).
 * EffectSsDFire_Init (0x3F33F4) and EffectSsDFire_CheckForObject, which it inlines, as mm's but for `this`, `self`
 * here, and MM3D's: life and fadeDelay are scaled by 3/2 (0x3F347C, 0x3F34D4), the texture index starts at the
 * frame count's low four bits (0x3F34B0), and in place of a display list the effect has a model of gameplay_keep
 * (object 1, CMB 14, CMAB 5), whose material animation loops at speed 2 from a random frame below 40 (0x3F34FC to
 * 0x3F3550). The object's slot is tested with < 0 (0x3F3424; mm's <= OBJECT_SLOT_NONE). */
#include "global.h"

#define rScale regs[0]
#define rTexIndex regs[1]
#define rAlpha regs[5]
#define rAlphaStep regs[6]
#define rFadeDelay regs[7]
#define rScaleStep regs[8]
#define rObjectSlot regs[9]

#define OBJECT_DODONGO 10

// mm's per-frame step, scaled to 30 fps (CONTRIBUTING: ungrouped, so it multiplies by 2 and then by 1/3).
#define STEP_30(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

extern "C" {

static s32 EffectSsDFire_CheckForObject(EffectSs* self, PlayState* play) {
    if (((self->rObjectSlot = Object_GetSlot(&play->objectCtx, OBJECT_DODONGO)) < 0) ||
        !Object_IsLoaded(&play->objectCtx, self->rObjectSlot)) {
        self->life = -1;
        self->draw = NULL;
        return false;
    }
    return true;
}

u32 EffectSsDFire_Init(PlayState* play, u32 index, EffectSs* self, void* initParamsx) {
    EffectSsDFireInitParams* initParams = (EffectSsDFireInitParams*)initParamsx;

    if (EffectSsDFire_CheckForObject(self, play)) {
        Math_Vec3f_Copy(&self->pos, &initParams->pos);
        Math_Vec3f_Copy(&self->velocity, &initParams->velocity);
        Math_Vec3f_Copy(&self->accel, &initParams->accel);
        self->life = initParams->life * 3.0f * 0.5f + 0.5f;
        self->rScale = initParams->scale;
        self->rScaleStep = initParams->scaleStep;
        self->draw = FUN_004c9d48;
        self->update = EffectSsDFire_Update;
        self->rTexIndex = play->frames & 0xF;
        self->rAlpha = initParams->alpha;
        self->rFadeDelay = self->life - (s32)(initParams->fadeDelay * 3.0f * 0.5f + 0.5f);
        self->rAlphaStep = initParams->alphaStep;
        self->unk_68 = FUN_00231cb0(play, 0, 1, 14, 5);
        self->unk_68->materialAnim->SetLoop(1);
        self->unk_68->materialAnim->SetSpeed(2.0f);
        self->unk_68->materialAnim->vfunc_3C(Rand_ZeroFloat(40.0f));

        return 1;
    }

    return 0;
}

#ifdef NON_MATCHING
// 17 off, same length. self stays in r4 from the entry, where the game keeps it in r2 until the object check.
void EffectSsDFire_Update(PlayState* play, u32 index, EffectSs* self) {
    self->rTexIndex = (self->rTexIndex + 1) & 0xF;
    self->rScale += STEP_30(self->rScaleStep);
    if (self->life < self->rFadeDelay) {
        self->rAlpha -= STEP_30(self->rAlphaStep);
        if (self->rAlpha < 0) {
            self->rAlpha = 0;
            self->life = -1;
        }
    }
    if (((self->rObjectSlot = Object_GetSlot(&play->objectCtx, OBJECT_DODONGO)) < 0) ||
        !Object_IsLoaded(&play->objectCtx, self->rObjectSlot)) {
        self->life = -1;
        self->draw = NULL;
    }
}
#endif
}
