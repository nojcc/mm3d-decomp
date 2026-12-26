/* RVCT 4.1 b1049 matched TU. */
/* The constructor of a channel (0x5DAD28, Unk63B520Node in include/sound/track.h), which FUN_005d8238 builds in a block
 * of its pool: it wants to know when memory goes away. Written from the game's code. */
#include "sound/track.h"

Unk63B520Node::Unk63B520Node() : unk_084(this), unk_134(0), unk_135(0), unk_136(0), unk_1A8(NULL) {
    FUN_001ccd78(FUN_001ccd24(), &unk_084);
}
