/* armcc 5.04 b82 matched TU. */
/* Two CMAB helpers AnimPlayer::SetAnim calls. No assert string names the file, so the names are
 * placeholders. */
#include "global.h"

extern "C" {

extern void* D_006A3A48;

void* FUN_001ccdb4(void) {
    return D_006A3A48;
}

void FUN_0022de10(void** out, void** located, s32 index) {
    char* inner = (char*)located[1];
    s32 count = *(s32*)(inner + 4);

    if (count <= index) {
        *out = NULL;
    } else {
        uint32_t* offsets = (uint32_t*)(inner + 8);

        *out = inner + offsets[index];
    }
}
}
