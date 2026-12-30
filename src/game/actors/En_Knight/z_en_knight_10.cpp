/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Knight/z_en_knight.c.
 * EnKnight_UpdateAfterImage, which is stored as the after-image's update at 0x3D13A0. `this` is `self`; Actor_Kill
 * takes thisx. MM3D's: once the skeleton's animation has ended, the next one is chosen by the one that played (0x3623CC
 * to 0x3624A0). The cases are in the order of the game's branches: 0, 1, 36, 35 (0x362464 to 0x3624A0). */
#include "game/actors/En_Knight/z_en_knight.h"

extern "C" {

void EnKnight_UpdateAfterImage(Actor* thisx, PlayState* play) {
    EnKnight* self = (EnKnight*)thisx;
    f32 maxStep;

    if (self->actor.params == EN_KNIGHT_PARAM_IGOS_HEAD_AFTERIMAGE) {
        maxStep = BREG(75) + 15.0f;
    } else {
        maxStep = BREG(78) + 8.0f;
    }

    Math_ApproachZeroF(&self->bodyAlpha, 1.0f, maxStep);

    if (self->bodyAlpha < 0.1f) {
        Actor_Kill(thisx);
    }

    if (FUN_0022dc60(&self->skelAnime, SkelAnime_GetEndFrame(&self->skelAnime), 2.0f / 3)) {
        switch (self->skelAnime.unk_3C.animation) {
            case 0:
                FUN_00512ba4(&self->skelAnime, 51);
                break;

            case 1:
                FUN_00512ba4(&self->skelAnime, 52);
                break;

            case 21:
                FUN_00512ba4(&self->skelAnime, 50);
                break;

            case 36:
                FUN_00512ba4(&self->skelAnime, 54);
                break;

            case 35:
                FUN_00512ba4(&self->skelAnime, 53);
                break;

            case 45:
                Animation_MorphToLoop(&self->skelAnime, 8, -5.0f);
                break;
        }
    }
}
}
