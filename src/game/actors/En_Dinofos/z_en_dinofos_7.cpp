/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dinofos/z_en_dinofos.c.
 * EnDinofos_StartBreatheFire, with EnDinofos_SetupBreatheFire inlined. `this` is `self`. MM3D's: the timer is 45
 * (mm's 20), the spheres' centres are floats, copied whole, and the light setting depends on the scene and is set
 * only while the play state's count of breaths (unk_CDEC) is 0. FUN_00512ba4 is mm's Animation_PlayLoop, and
 * FUN_0022dc60 its Animation_OnFrame with the rate of 2/3. */
#include "game/actors/En_Dinofos/z_en_dinofos.h"

extern "C" {

#ifdef NON_MATCHING
// About 43 words off: registers, and the copies of the spheres' centres.
static void EnDinofos_SetupBreatheFire(EnDinofos* self, PlayState* play) {
    s32 i;
    Spheref* worldSphere;

    FUN_00512ba4(&self->skelAnime, 3);
    self->attackTimer = 45;
    self->actor.speed = 0.0f;
    self->bodyAndFireCollider.base.atFlags |= AT_ON;
    EnDinofos_EnableBumperCollision(self);

    for (i = DINOFOS_COLLIDER_FIRE_START_INDEX; i < ARRAY_COUNT(self->bodyAndFireColliderElements); i++) {
        worldSphere = &self->bodyAndFireCollider.elements[i].dim.worldSphere;
        worldSphere->center = self->bodyPartsPos[DINOFOS_BODYPART_JAW];
    }

    if (play->unk_CDEC == 0) {
        switch (play->sceneNum) {
            case SCENE_MITURIN:
                play->lightSettingOverride = 11;
                break;
            case SCENE_HAKUGIN:
                play->lightSettingOverride = 15;
                break;
            case SCENE_RANDOM:
                play->lightSettingOverride = 9;
                break;
            case SCENE_LAST_LINK:
                play->lightSettingOverride = 10;
                break;
        }
    }
    play->unk_CDEC++;

    self->actionFunc = EnDinofos_BreatheFire;
}

void EnDinofos_StartBreatheFire(EnDinofos* self, PlayState* play) {
    Math_ScaledStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0x800);
    Math_StepToF(&self->actor.speed, 0.0f, 0.5f);
    if (SkelAnime_Update(&self->skelAnime)) {
        EnDinofos_SetupBreatheFire(self, play);
    } else if (!EnDinofos_Dodge(self, play) && FUN_0022dc60(&self->skelAnime, 12.0f, 2.0f / 3)) {
        self->actor.speed = 8.0f;
    }
}
#endif
}
