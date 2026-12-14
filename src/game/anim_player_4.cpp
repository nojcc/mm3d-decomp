/* armcc 5.04 b82 matched TU. */
/* A CMAB helper AnimPlayer::SetAnim calls (0x2292D0). No assert string names the file, so the name is a
 * placeholder. It stores the block and the address block + the word at +0xC. */
#include "global.h"

extern "C" {

void FUN_002292d0(void** out, char* block) {
    out[0] = block;
    out[1] = block + *(uint32_t*)(block + 0xC);
}
}
