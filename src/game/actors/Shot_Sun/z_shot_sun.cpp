/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Shot_Sun/z_shot_sun.c. Function bodies unchanged but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and in ShotSun_TriggerFairy MM3D's: CutsceneManager_IsNext, Actor_Spawn and CutsceneManager_Queue
 * take MM3D's extra arguments (0, 1 and 1), ACTOR_DEMO_KANKYO and NA_SE_EV_TRE_BOX_APPEAR are MM3D's ids, and the
 * sound plays at actor.world.pos (mm's at projectedPos). Its timer stays 50 (not scaled to 30 fps). */
#include "game/actors/Shot_Sun/z_shot_sun.h"

extern "C" {

void ShotSun_Destroy(Actor* thisx, PlayState* play) {
    ShotSun* self = (ShotSun*)thisx;

    if ((SHOTSUN_GET_TYPE(thisx) != SHOTSUN_FAIRY_SPAWNER_SUNS) &&
        (SHOTSUN_GET_TYPE(thisx) != SHOTSUN_FAIRY_SPAWNER_STORMS)) {
        Collider_DestroyCylinder(play, &self->collider);
    }
}

void ShotSun_UpdateForOcarina(ShotSun* self, PlayState* play) {
    s32 type = SHOTSUN_GET_TYPE(&self->actor);

    if (play->msgCtx.ocarinaMode == OCARINA_MODE_EVENT) {
        switch (play->msgCtx.lastPlayedSong) {
            case OCARINA_SONG_STORMS:
                if (type == SHOTSUN_FAIRY_SPAWNER_STORMS) {
                    self->actionFunc = ShotSun_TriggerFairy;
                    play->msgCtx.ocarinaMode = OCARINA_MODE_END;
                }
                break;

            case OCARINA_SONG_SUNS:
                if (type == SHOTSUN_FAIRY_SPAWNER_SUNS) {
                    self->actionFunc = ShotSun_TriggerFairy;
                    play->msgCtx.ocarinaMode = OCARINA_MODE_END;
                }
                break;
        }
    }
}

void ShotSun_TriggerFairy(ShotSun* self, PlayState* play) {
    if ((self->actor.csId == CS_ID_NONE) || CutsceneManager_IsNext(self->actor.csId, 0)) {
        if (self->actor.csId != CS_ID_NONE) {
            CutsceneManager_Start(self->actor.csId, &self->actor);
        }

        self->actionFunc = ShotSun_SpawnFairy;
        self->timer = 50;

        //! @bug: This Demo_Kankyo spawn will crash because parameter 0x11 is an invalid value (type goes up to 4)
        Actor_Spawn(&play->actorCtx, play, ACTOR_DEMO_KANKYO, self->actor.home.pos.x, self->actor.home.pos.y,
                    self->actor.home.pos.z, 0, 0, 0, 0x11, 1);

        Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_TRE_BOX_APPEAR);
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
}
