/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Shot_Sun/z_shot_sun.c. Function bodies unchanged but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d. */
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
}
