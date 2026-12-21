/* armcc 5.04 b82 matched TU. */
/* FUN_001bdd20 (0x1BDD20): true when SREG(89), mm's R_PICTO_PHOTO_STATE (include/regs.h), is 8, a state past mm's
 * PICTO_PHOTO_STATE_READY (callers 0x188354, 0x5A6CB0, FUN_005c280c, 0x5C3138). Written from the game's code: no
 * zeldaret counterpart. FUN_001bdcfc (0x1BDCFC) is true when it is mm's PICTO_PHOTO_STATE_OFF (callers 0x188354 and
 * 0x59A548). No assert string names the file, so the name is a placeholder. */
#include "global.h"
#include "z3Dregs.h"

#define R_PICTO_PHOTO_STATE SREG(89)

#define PICTO_PHOTO_STATE_OFF 0

extern "C" bool FUN_001bdcfc(void) {
    return R_PICTO_PHOTO_STATE == PICTO_PHOTO_STATE_OFF;
}

extern "C" bool FUN_001bdd20(void) {
    return R_PICTO_PHOTO_STATE == 8;
}
