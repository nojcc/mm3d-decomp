/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Test5/z_en_test5.c.
 * EnTest5_Update, in its own unit so EnTest5_SetupAction stays inlined in z_en_test5.cpp.
 * MM3D's edits: the steam is every 6 frames (mm's 4, at 30 fps), steamPos.y is minPos.y where mm's adds
 * 10.0f, and the steam velocity is 0 where mm's sets y to 0.5f. */
#include "game/actors/En_Test5/z_en_test5.h"

extern "C" {

#ifdef NON_MATCHING
// 23 off, same length. The locals sit at different stack slots, so every store and the raycast's
// pointers move, and the floor test is vcmpe the other way (bcs where the game is ble).
void EnTest5_Update(EnTest5* self, PlayState* play) {
    Vec3f steamPos;
    CollisionPoly* poly;

    self->actionFunc(self, play);

    // If it's the hot spring variant, generate steam clouds
    if (ENTEST5_IS_HOT_SPRING(&self->actor) && ((play->frames % 6) == 0)) {
        steamPos.x = self->minPos.x + (Rand_ZeroOne() * self->xLength);
        steamPos.y = self->minPos.y + 100.0f;
        steamPos.z = self->minPos.z + (Rand_ZeroOne() * self->zLength);

        if ((BgCheck_EntityRaycastFloor2(play, &play->colCtx, &poly, &steamPos) + 10.0f) < self->minPos.y) {
            Vec3f steamVel;

            steamPos.y = self->minPos.y;
            steamVel.y = 0.0f;
            steamVel.x = 0.0f;
            steamVel.z = 0.0f;

            EffectSsIceSmoke_Spawn(play, &steamPos, &steamVel, &gZeroVec3f, -200 - (s32)(Rand_ZeroOne() * 50.0f));
        }
    }
}
#endif
}
