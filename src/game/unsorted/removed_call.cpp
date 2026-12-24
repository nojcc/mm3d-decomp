/* armcc 5.04 b82 matched TU. */
/* RemovedCall, which stands for a call the linker made a NOP because its callee is empty, where nothing tells which
 * empty function that was (symbols/removed.csv). The game has no copy of it. */
#include "global.h"

extern "C" {

void RemovedCall(void* arg) {
}
}
