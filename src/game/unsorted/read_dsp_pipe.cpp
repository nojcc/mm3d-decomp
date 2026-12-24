/* armcc 5.04 b82 matched TU. */
/* DSP_ReadPipeIfPossible_WithSession (0x17AAE0): reads a pipe of the program's session, or fails without one. Written
 * from the game's code. */
#include "global.h"
#include "unk_6a3ea4.h"
#include "grezzo/result.h"

extern "C" {

Result DSP_ReadPipeIfPossible_WithSession(s32 channel, void* buffer, u32 size, u16* read) {
    Result result = 0xC8A0A7F8;

    if (D_006A3EA4.session == NULL) {
        *read = 0;
        return result;
    }
    result = DSP_ReadPipeIfPossible(D_006A3EA4.session, channel, 0, buffer, size, read);
    return result;
}
}
