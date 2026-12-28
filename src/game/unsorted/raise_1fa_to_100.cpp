/* armcc 5.04 b82 matched TU. */
/* FUN_0025f534 (0x25F534): raises the byte at +0x1FA by 3, to at most 100, while it is below 100. Written from the
 * game's code. */
#include "global.h"
#include "game/actors/Oceff_Storm/z_oceff_storm.h"

extern "C" {

void FUN_0025f534(OceffStorm* self) {
    if (self->primColorAlpha < 100) {
        self->primColorAlpha += 3;
        if (self->primColorAlpha > 100) {
            self->primColorAlpha = 100;
        }
    }
}
}
