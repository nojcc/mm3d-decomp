/* armcc 5.04 b82 matched TU. */
/* FUN_001fbeb8 (0x1FBEB8): gives back each model passed, up to NULL. Written from the game's code. */
#include "global.h"
#include <stdarg.h>

extern "C" {

void FUN_001fbeb8(void* owner, ...) {
    va_list args;
    s32 count = 0;
    void* mgr = FUN_001f19e8();

    va_start(args, owner);
    while (true) {
        void* model = va_arg(args, void*);

        if (model == NULL) {
            break;
        }
        FUN_001ee4b4(mgr, model);
        count++;
        D_0064FB70[0]--;
    }
    va_end(args);
    if (count > 0) {
        D_0064FB70[1]--;
    }
}
}
