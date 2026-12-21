/* armcc 5.04 b82 matched TU. */
/* FUN_002218b4 (0x2218B4): whether none of the circle pad's direction bits (0xF0000000) are set in the button word
 * at +0x8 of the pad state the player reads (Player +0x129CC; docs/motion.md); callers include Player_UpdateLook.
 * Written from the game's code: no zeldaret counterpart. No assert string names the file, so the name is a
 * placeholder. */
#include "global.h"

typedef struct Unk2218B4Pad {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ u32 buttons; // the circle pad's directions are 0xF0000000
} Unk2218B4Pad;

extern "C" bool FUN_002218b4(Unk2218B4Pad* pad) {
    return (pad->buttons & 0xF0000000) == 0;
}
