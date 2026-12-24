/* armcc 5.04 b82 matched TU. */
/* FUN_00299d84 (0x299D84): plays the walking sound, follows cue channel +0x1178 and updates the skeleton at +0x218.
 * Written from the game's code. */
#include "game/actors/En_Horse/z_en_horse.h"

extern "C" {

s32 FUN_00299d84(EnHorse* self, PlayState* play) {
    EnHorse_PlayWalkingSound(self);
    Cutscene_ActorTranslateAndYaw(&self->actor, play, self->cueChannel);
    return SkelAnime_Update(&self->skelAnime);
}
}
