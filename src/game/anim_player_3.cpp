/* armcc 5.04 b82 matched TU. */
/* AnimPlayer's group test, in its own unit so the getter it calls is not inlined.
 * No assert string names the file these come from, so the name is a placeholder.
 * Slot 13: the virtual group getter, then that bit of the word at 0x6A3A18 (docs/grezzo_classes.md). */
#include "global.h"

extern uint32_t D_006A3A18;

int AnimPlayer::FUN_00610a18() {
    uint8_t group = FUN_00610a44();

    return (D_006A3A18 & (1 << group)) != 0;
}
