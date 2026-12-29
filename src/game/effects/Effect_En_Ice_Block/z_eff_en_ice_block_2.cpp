/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/effects/ovl_Effect_En_Ice_Block/z_eff_en_ice_block.c.
 * EffectEnIceBlock_Update. `this` is `self`. MM3D's: the turn is stepped at 2/3, the water box can belong to a moving
 * collision (0x4AB8B0), and its surface comes from FUN_0048af28.
 * Below the surface it makes a ripple and ends (0x4F2558 to 0x4F258C), and mm's EffectEnIceBlock_CheckIceBlockObject is
 * not called. */
#include "global.h"
#include "z3Dbgcheck.h"

extern "C" {

#ifdef NON_MATCHING
// About 20 words off: the registers of the two conversions of the step.
#define rScale regs[1]
#define rRot regs[2]
#define rRotVel regs[3]
// A step of mm's 20 frames a second at 30, rounded to the nearest.
#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

void EffectEnIceBlock_Update(PlayState* play, u32 index, EffectSs* self) {
    WaterBox* waterBox;
    s32 bgId;
    s16 waterBoxNum;
    CollisionHeader* colHeader;

    self->rRot += STEP_30FPS(self->rRotVel);

    waterBoxNum = FUN_004c0db8(play, &play->colCtx, &self->pos, 3.0f, &waterBox, &bgId);
    colHeader = BgCheck_GetCollisionHeader(&play->colCtx, bgId);

    if (waterBoxNum != -1 && colHeader != NULL && waterBoxNum < colHeader->numWaterBoxes) {
        s32 ySurface = FUN_0048af28(&play->colCtx, waterBoxNum, bgId);

        if (self->pos.y <= ySurface) {
            EffectSsGRipple_Spawn(play, &self->pos, 150, 650, 0);
            self->life = -1;
        }
    }
}
#endif
}
