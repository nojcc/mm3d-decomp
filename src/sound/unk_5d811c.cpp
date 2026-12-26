/* RVCT 4.1 b1049 matched TU. */
/* The constructor of a sequence's track (0x5D811C, Unk63B520 in include/sound/track.h). Written from the game's code.
 */
#include "sound/track.h"

Unk63B520::Unk63B520() : unk_005(0), voice(NULL), nodes(NULL) {
    FUN_005d7f9c();
}
