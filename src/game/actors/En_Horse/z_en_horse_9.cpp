/* armcc 5.04 b82 matched TU. */
/* FUN_003fc680 (0x3FC680): as mm's EnHorse_Inactive: comes when its song is played, and then follows. Written from the
 * game's code. */
#include "global.h"
#include "game/actors/En_Horse/z_en_horse.h"

extern "C" {

void FUN_003fc680(EnHorse* self, PlayState* play) {
    if (gHorsePlayedEponasSong && self->type == 2) {
        gHorsePlayedEponasSong = false;
        if (EnHorse_Spawn(self, play)) {
            if (self->type == 2) {
                Audio_PlaySfx(0x100029A);
            }
            self->actor.cullingVolumeScale = 1200.0f;
            self->stateFlags &= ~0x2000;
            gCommonData.save.horseSceneId = play->sceneNum;
        }
    }
    if (!(self->stateFlags & 0x2000)) {
        self->followTimer = 0;
        EnHorse_SetFollowAnimation(self, play);
        self->actor.params = 0;
        self->collider1.base.ocFlags1 |= OC1_ON;
        self->collider2.base.ocFlags1 |= OC1_ON;
        self->colliderJntSph.base.ocFlags1 |= OC1_ON;
    }
}
}
