/* armcc 5.04 b82 matched TU. */
/* FUN_00162090 (0x162090): clears the light event at +0x22088 of the file request queue, which FUN_00105730 sets up.
 * Written from the game's code. */
#include "global.h"
#include "grezzo/class_00639d78.h"

extern "C" {

void FUN_00162090(Unk6F8180* self) {
    FUN_0016209c(&self->unk_22088);
}
}
