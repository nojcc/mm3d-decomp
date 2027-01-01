/* RVCT 4.1 b1049 matched TU. */
/* FUN_00121904 (0x121904): clears a new thread's 16 storage slots (docs/sdk.md). No assert string names the file, so
 * the name is a placeholder. Written from the game's code. */
#include "sdk/ipc.h"

extern "C" {

void FUN_00121904(void) {
    ThreadLocalStorage* tls = GetThreadLocalStorage();

    for (s32 i = 0; i < 16; i++) {
        tls->unk_00[i] = 0;
    }
}
}
