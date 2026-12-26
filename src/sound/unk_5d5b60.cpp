/* RVCT 4.1 b1049 matched TU. */
/* FUN_005d5b60 (0x5D5B60) ends an Unk63B4A8 (include/sound/unk_63b4a8.h) unless it is over: clears its archive. The two
 * tasks that load a sound's files call it (0x5D83A4 and 0x5D9890). Written from the game's code. */
#include "sound/unk_63b4a8.h"

void Unk63B4A8::FUN_005d5b60() {
    if (!unk_261) {
        unk_260 = 0;
        unk_261 = 1;
        FUN_005d5804(this, NULL);
    }
}
