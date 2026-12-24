/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Ending_Hero2/z_en_ending_hero2.c. FUN_004b703c, mm's
 * EnEndingHero2_Destroy by the destroy slot of the actor's profile (0x67584C). mm's is empty; MM3D's frees the
 * skeleton. */
#include "game/actors/En_Ending_Hero2/z_en_ending_hero2.h"

extern "C" {

void FUN_004b703c(Actor* thisx, PlayState* play) {
    EnEndingHero2* self = (EnEndingHero2*)thisx;

    FUN_001fd148(&self->skelAnime);
}
}
