/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Ikana_Dharma/z_bg_ikana_dharma.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the file-level
 * sFirstHitBgIkanaDharma lives in PlayState; BgIkanaDharma_SpawnEffects is static (MM3D inlines it); and before
 * BgIkanaDharma_WaitForCutsceneToEnd kills the piece it sets switch flag 35 if unk_270 is set (not in mm).
 */
#include "game/actors/Bg_Ikana_Dharma/z_bg_ikana_dharma.h"

extern "C" {

#ifdef NON_MATCHING
// 34 words off: the game reloads scale.x and scale.y from the actor after storing scale.x and scale.z, and reaches
// unk_270 through the this + 0x200 base it keeps for cutsceneFramesRemaining; armcc forwards the stored values (with
// the helper defined after its caller too).
static void BgIkanaDharma_SpawnEffects(BgIkanaDharma* self, PlayState* play) {
    s32 pad;
    Vec3f pos;
    Vec3f velocity;
    Vec3f accel;
    s32 i;
    f32 initialRadius = self->dyna.actor.scale.x * 200.0f;
    f32 initialY = self->dyna.actor.scale.y * 50.0f;

    for (i = 0; i < 4; i++) {
        f32 speed = (Rand_ZeroOne() * 5.0f) + 5.0f;
        s16 angle = (Rand_Next() >> 0x12) + self->dyna.actor.world.rot.y + 0x6000;
        f32 dirX = Math_SinS(angle);
        f32 dirZ = Math_CosS(angle);

        pos.x = (dirX * initialRadius) + self->dyna.actor.world.pos.x;
        pos.y = self->dyna.actor.world.pos.y + initialY;
        pos.z = (dirZ * initialRadius) + self->dyna.actor.world.pos.z;
        velocity.x = speed * dirX;
        velocity.y = Rand_ZeroOne() + 0.5f;
        velocity.z = speed * dirZ;
        accel.x = velocity.x * -0.05f;
        accel.y = -0.15f;
        accel.z = velocity.z * -0.05f;
        EffectSsKirakira_SpawnSmallYellow(play, &pos, &velocity, &accel);
    }
}

void BgIkanaDharma_WaitForCutsceneToEnd(BgIkanaDharma* self, PlayState* play) {
    if (self->cutsceneFramesRemaining > 0) {
        self->cutsceneFramesRemaining--;

        if (self->cutsceneFramesRemaining == 0) {
            if (play->sFirstHitBgIkanaDharma == &self->dyna.actor) {
                play->sFirstHitBgIkanaDharma = NULL;
            }

            CutsceneManager_Stop(self->dyna.actor.csId);
        }
    }

    if (Math_StepToF(&self->dyna.actor.scale.y, 0.0f, 1.0f / 300.0f)) {
        if (self->unk_270) {
            Flags_SetSwitch(play, 35);
        }
        Actor_Kill(&self->dyna.actor);
        return;
    }

    self->dyna.actor.scale.x = self->dyna.actor.scale.y * 3.0f;
    self->dyna.actor.scale.z = self->dyna.actor.scale.y * 3.0f;
    BgIkanaDharma_SpawnEffects(self, play);
}
#endif
}
