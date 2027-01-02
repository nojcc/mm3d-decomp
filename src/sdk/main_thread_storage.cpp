/* RVCT 4.1 b1049 matched TU. */
/* FUN_00108314 (0x108314): keeps the address of the calling thread's local storage, called once as the program starts
 * (docs/sdk.md). No assert string names the file, so the name is a placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/ipc.h"

extern "C" {

void FUN_00108314(void) {
    D_006A404C.unk_4 = GetThreadLocalStorage();
}
}
