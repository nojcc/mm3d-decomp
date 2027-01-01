/* RVCT 4.1 b1049 matched TU. */
/* The address of a thread's C++ exception globals pointer (docs/sdk.md). No assert string names the file, so the name
 * is a placeholder. Written from the game's code. */
#include "sdk/ipc.h"

extern "C" {

// FUN_0015af6c (0x15AF6C): __cxa_get_globals (0x1002AA) calls it.
void** FUN_0015af6c(void) {
    return &GetThreadLocalStorage()->exceptionGlobals;
}
}
