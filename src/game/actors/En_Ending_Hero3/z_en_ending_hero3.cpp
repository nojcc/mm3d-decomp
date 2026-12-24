/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Ending_Hero3/z_en_ending_hero3.c. FUN_004b7160, mm's
 * EnEndingHero3_Destroy by the destroy slot of the actor's profile (0x67586C). mm's is empty; MM3D's frees the
 * skeleton. */
#include "game/actors/En_Ending_Hero3/z_en_ending_hero3.h"

extern "C" {

void FUN_004b7160(Actor* thisx, PlayState* play) {
    EnEndingHero3* self = (EnEndingHero3*)thisx;

    FUN_001fd148(&self->skelAnime);
}
}
