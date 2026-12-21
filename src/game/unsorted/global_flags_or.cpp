/* armcc 5.04 b82 matched TU. */
/* FUN_001df7b4 (0x1DF7B4): ORs the word at D_006A0160 into the word at D_006A0158 (callers 0x1E1260, 0x21E194 and
 * 0x44B318). Written from the game's code: no zeldaret counterpart. No assert string names the file, so the name is a
 * placeholder. */
#include "global.h"

extern "C" {

extern u32 D_006A0158;
extern u32 D_006A0160;

void FUN_001df7b4(void) {
    D_006A0158 |= D_006A0160;
}
}
