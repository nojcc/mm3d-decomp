/* RVCT 4.1 b1049 matched TU. */
/* FUN_005d5e6c (0x5D5E6C; include/sound/loader.h): clears the object's member at +4, with the function that follows it
 * in the game. Written from the game's code. */
#include "sound/loader.h"

extern "C" void FUN_005d5e6c(Unk60CC2C* self) {
    FUN_005d5e74(&self->reader);
}
