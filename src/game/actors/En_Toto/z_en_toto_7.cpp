/* armcc 5.04 b82 matched TU. */
/* FUN_002ad390 (0x2AD390): starts the animation 7 in the scene 0x12 and 11 elsewhere. Written from the game's code. */
#include "game/actors/En_Toto/z_en_toto.h"

extern "C" {

void FUN_002ad390(EnToto* self, PlayState* play) {
    AnimationHeader* anim = ENTOTO_ANIM_IDLE_STANDING;

    if (play->sceneNum == SCENE_SONCHONOIE) {
        anim = ENTOTO_ANIM_IDLE_SITTING;
    }
    Animation_MorphToLoop(&self->skelAnime, anim, -4.0f);
}
}
