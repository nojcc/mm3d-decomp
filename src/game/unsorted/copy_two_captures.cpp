/* armcc 5.04 b82 matched TU. */
/* FUN_00154378 (0x154378): copies the display's capture information, one field at a time. Written from the game's code.
 */
#include "global.h"

struct Unk154378 {
    u32 v[8];
};

extern "C" {

void FUN_00154378(Unk154378* out) {
    if (out != NULL) {
        Unk154378 t;

        FUN_00164e24(&t);
        out->v[0] = t.v[0];
        out->v[1] = t.v[1];
        out->v[4] = t.v[4];
        out->v[5] = t.v[5];
        out->v[2] = t.v[2];
        out->v[6] = t.v[6];
        out->v[3] = t.v[3];
        out->v[7] = t.v[7];
    }
}
}
