/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Ending_Hero5/z_en_ending_hero5.c. FUN_004b74f0, mm's
 * EnEndingHero5_Destroy by the destroy slot of the actor's profile (0x6758AC). mm's is empty; MM3D's frees the
 * skeleton. */
#include "game/actors/En_Ending_Hero5/z_en_ending_hero5.h"

extern "C" {

void FUN_004b74f0(Actor* thisx, PlayState* play) {
    EnEndingHero5* self = (EnEndingHero5*)thisx;

    FUN_001fd148(&self->skelAnime);
}
}
