/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fish/z_en_fish.c.
 * FUN_003d50d0, mm's EnFish_Destroy by its slot in the actor's profile (0x682AB4), with mm's play2. `this` is `self`.
 * MM3D's: the skeleton is freed too (0x3D50E8). */
#include "game/actors/En_Fish/z_en_fish.h"

extern "C" {

void FUN_003d50d0(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    EnFish* self = (EnFish*)thisx;

    Collider_DestroyJntSph(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
