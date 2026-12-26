/* RVCT 4.1 b1049 matched TU. */
/* The two command lists (include/sound/command.h), each made the first time it is asked for: FUN_001665a8 (0x1665A8)
 * has the sound thread's and FUN_0017d1e0 (0x17D1E0) the loading thread's. Written from the game's code. */
#include "sound/command.h"

extern "C" {

SoundCommandList* FUN_001665a8(void) {
    static SoundCommandList sSoundThreadList;

    return &sSoundThreadList;
}

SoundCommandList* FUN_0017d1e0(void) {
    static SoundCommandList sLoaderList;

    return &sLoaderList;
}
}
