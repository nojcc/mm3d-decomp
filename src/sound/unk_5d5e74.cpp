/* RVCT 4.1 b1049 matched TU. */
/* FUN_005d5e74 (0x5D5E74; include/sound/loader.h): clears its two words. Written
 * from the game's code. */
#include "sound/loader.h"

extern "C" void FUN_005d5e74(Unk5D5E74* self) {
    self->unk_0 = 0;
    self->unk_4 = 0;
}
