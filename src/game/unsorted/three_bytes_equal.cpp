/* armcc 5.04 b82 matched TU. */
/* FUN_005e29d8 (0x5E29D8): whether the first three bytes D_006A3A84 points to are its argument's. Written from the
 * game's code. */
#include "global.h"
#include <string.h>

extern "C" {

bool FUN_005e29d8(void* arg0) {
    return memcmp(D_006A3A84, arg0, 3) == 0;
}
}
