/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Lightswitch/z_obj_lightswitch.c.
 * ObjLightSwitch_Disabled. mm's `this` is `self`. MM3D's: the step is 7 (0x2AA864; mm's 0xA); red and green are both
 * 213 a frame above 155 << 6, for 30 frames a second, and green is stored twice (0x2AA90C, 0x2AA92C); the face sleeps
 * at 24 (0x2AA940), and at 27 it becomes 1 and the switch sounds (0x2AA950), where mm does both at 15. */
#include "game/actors/Obj_Lightswitch/z_obj_lightswitch.h"

#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

extern "C" {

#ifdef NON_MATCHING
// 2 words off: the register of the face's 1 (0x2AA958).
void ObjLightSwitch_Disabled(ObjLightswitch* self, PlayState* play) {
    self->colorShiftTimer--;
    Math_StepToS(&self->edgeRotSpeed, 0, 7);
    self->edgeRot += self->edgeRotSpeed;
    self->colorR = (STEP_30FPS(self->colorShiftTimer) * 213) + (155 << 6);
    self->colorG = (STEP_30FPS(self->colorShiftTimer) * 213) + (155 << 6);
    self->colorG = (STEP_30FPS(self->colorShiftTimer) * 213) + (155 << 6);

    if (self->colorShiftTimer <= 0) {
        FUN_003bed80(self);
    } else if (self->colorShiftTimer == 24) {
        self->faceState = LIGHTSWITCH_FACE_ASLEEP;
    } else if (self->colorShiftTimer == 27) {
        self->faceState = 1;
        Actor_PlaySfx(&self->actor, NA_SE_EV_FOOT_SWITCH);
    }
}
#endif
}
