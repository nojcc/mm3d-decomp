/* armcc 5.04 b82 matched TU. */
/* Destroys a cylinder at +0x1FC, then frees the model at +0x1F8 through FUN_004d196c.
 * The list pairs 0x3B3CD8 with oot3d's BgHidanFirewall_Destroy; that actor's copies are
 * FUN_003262d8 and FUN_003d56a4, which free the model at +0x254. No assert string names this file. */
#include "global.h"

extern "C" {

void FUN_003b3cd8(char* self, PlayState* play) {
    Collider_DestroyCylinder(play, (ColliderCylinder*)(self + 0x1FC));
    FUN_004d196c(self, self + 0x1F8, NULL);
}
}
