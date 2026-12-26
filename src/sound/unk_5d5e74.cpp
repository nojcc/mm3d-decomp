/* RVCT 4.1 b1049 matched TU. */
/* FUN_005d5e74 (0x5D5E74; include/sound/loader.h): clears its two words. Written
 * from the game's code. */
#include "sound/loader.h"

extern "C" void FUN_005d5e74(Unk1CDC1C* self) {
    self->unk_0 = NULL;
    self->unk_4 = NULL;
}
