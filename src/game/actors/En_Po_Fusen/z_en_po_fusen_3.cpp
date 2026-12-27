/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Po_Fusen/z_en_po_fusen.c.
 * EnPoFusen_Idle. `this` is `self`. MM3D's: the three angles step by 2/3 of mm's 0x190, 0x5DC and 0x9C4 (0x3647F8 to
 * 0x36481C); the home position is copied through core registers (0x3647D8 to 0x3647F0), CopyVec3f; the height is added
 * to world.pos.y in one step, a fused multiply-add stored before shape.rot.y (0x364830 to 0x364844), where mm keeps it
 * in a local and adds it after; and Actor_UpdateBgCheckInfo is called at the end (0x3649E0). */
#include "copy_vec3f.h"
#include "game/actors/En_Po_Fusen/z_en_po_fusen.h"

extern "C" {

void EnPoFusen_Idle(EnPoFusen* self, PlayState* play) {
    f32 shadowScaleTmp;
    f32 shadowAlphaTmp;

    CopyVec3f(&self->actor.world.pos, &self->actor.home.pos);
    self->randScaleChange += 267;
    self->randXZRotChange += 1000;
    self->randBaseRotChange += 1667;
    self->actor.world.pos.y += 50.0f * Math_SinS(self->randScaleChange);
    self->actor.shape.rot.y += self->randYRotChange;
    self->actor.shape.rot.z = (Math_SinS(self->randBaseRotChange) * 910.0f);

    if ((self->randScaleChange < 0x4000) && (self->randScaleChange > -0x4000)) {
        Math_SmoothStepToS(&self->limbRotChainAndLantern, 0x38E, 0x14, 0xBB8, 0x64);
    } else {
        Math_SmoothStepToS(&self->limbRotChainAndLantern, 0x71C, 0x8, 0xBB8, 0x64);
    }

    self->avgBaseRotation = self->limbRotChainAndLantern * 3;
    self->limbRotYRightUpperArm = (Math_SinS(self->randBaseRotChange + 0x38E3) * self->avgBaseRotation);
    self->limb46Rot = (Math_SinS(self->randBaseRotChange) * self->avgBaseRotation);
    self->limb57Rot = (Math_SinS(self->randBaseRotChange - 0x38E3) * self->avgBaseRotation);
    self->limbRotLeftHand = (Math_SinS(self->randBaseRotChange - 0x71C6) * self->avgBaseRotation);

    shadowScaleTmp = ((1.0f - Math_SinS(self->randScaleChange)) * 10.0f) + 50.0f;
    shadowAlphaTmp = ((1.0f - Math_SinS(self->randScaleChange)) * 75.0f) + 100.0f;
    self->actor.shape.shadowScale = shadowScaleTmp;
    self->actor.shape.shadowAlpha = CLAMP_MAX(shadowAlphaTmp, 255.0f);

    Actor_UpdateBgCheckInfo(play, &self->actor, 0.0f, 0.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);
}
}
