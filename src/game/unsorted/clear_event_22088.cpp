/* armcc 5.04 b82 matched TU. */
/* FUN_00162090 (0x162090): clears the light event at +0x22088, which FUN_00105730 sets up. Written from the game's
 * code. */
#include "global.h"

struct Unk162090 {
    /* 0x00000 */ char unk_00000[0x22088];
    /* 0x22088 */ OsLightEvent unk_22088;
};

extern "C" {

void FUN_00162090(Unk162090* self) {
    FUN_0016209c(&self->unk_22088);
}
}
