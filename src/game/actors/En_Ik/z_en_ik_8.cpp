/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ik/z_en_ik.c.
 * FUN_00553be0 is mm's EnIk_Die. `this` is `self`. MM3D's: invincibilityFrames is 18 (0x553C38), the timer 36
 * (0x553C58), the sound lasts 47 frames (0x553C64), the timer is turned into mm's 20 frames a second (0x553C84 to
 * 0x553CB0), no item is dropped, the step is tested by FUN_0022dc60 at frame 39, and a second sound is played
 * (0x553DB0). */
#include "game/actors/En_Ik/z_en_ik.h"

// 30 frames a second to mm's 20, rounded.
#define IK_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

extern "C" {

#ifdef NON_MATCHING
// About 42 words off: the registers of play and of the constants, and the arguments on the stack (0x553D18).
void FUN_00553be0(EnIk* self, PlayState* play) {
    static Vec3fCtor sEffectVelAndAccel(0.0f, 0.5f, 0.0f);
    s32 i;
    Vec3f effectPos;

    self->invincibilityFrames = 18;
    if (SkelAnime_Update(&self->skelAnime)) {
        if (self->timer == 36) {
            FUN_004b4e44(play, &self->actor.world.pos, 47, NA_SE_EN_COMMON_EXTINCT_LEV);
        }

        if (self->timer != 0) {
            self->timer--;
            for (i = 6 - (IK_30FPS(self->timer) >> 2); i >= 0; i--) {
                effectPos.x = Rand_CenteredFloat(80.0f) + self->actor.world.pos.x;
                effectPos.z = Rand_CenteredFloat(80.0f) + self->actor.world.pos.z;
                effectPos.y = Rand_CenteredFloat(50.0f) + (self->actor.world.pos.y + 20.0f);
                func_800B3030(play, &effectPos, &sEffectVelAndAccel, &sEffectVelAndAccel, 100, 0, 2, 11);
            }
            if (self->timer == 0) {
                CutsceneManager_Stop(self->actor.csId);
                Actor_Kill(&self->actor);
            }
        }
    } else if (FUN_0022dc60(&self->skelAnime, 39.0f, 2.0f / 3.0f)) {
        Actor_PlaySfx(&self->actor, 0x1000590); // mm's NA_SE_EN_IRONNACK_WALK
        Actor_PlaySfx(&self->actor, 0x1000742);
    }
}
#endif
}
