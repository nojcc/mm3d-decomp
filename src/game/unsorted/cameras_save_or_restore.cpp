/* armcc 5.04 b82 matched TU. */
/* FUN_0013fcc4 (0x13FCC4): calls FUN_0013fcd8 when its argument is NULL, else FUN_0013fd48 (docs/sdk.md). Written
 * from the game's code. */
#include "global.h"
#include "sdk/camera.h"

extern "C" {

void FUN_0013fcc4(void* self) {
    if (self == NULL) {
        FUN_0013fcd8();
    } else {
        FUN_0013fd48();
    }
}
}
