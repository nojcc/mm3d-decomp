/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Niw/z_en_niw.c.
 * EnNiw_CuccoStorm. Its own file, so EnNiw_SpawnAttackNiw stays out of line, as in z_en_niw_2.cpp.
 * MM3D's: the storm starts at speed 3, and the running update is called with true. */
#include "game/actors/En_Niw/z_en_niw.h"

extern "C" {

void EnNiw_CuccoStorm(EnNiw* self, PlayState* play) {
    EnNiw_SpawnAttackNiw(self, play);
    if (self->cuccoStormTimer == 1) {
        self->actor.speed = 3.0f;
        self->isRunningRight = Rand_ZeroFloat(1.99f);
        self->hopTimer = 0; // mm's generalTimer1
        self->unkTimer24E = self->hopTimer;
        self->unkTimer24C = self->hopTimer;
    } else {
        EnNiw_UpdateRunning(self, play, true);
    }
}
}
