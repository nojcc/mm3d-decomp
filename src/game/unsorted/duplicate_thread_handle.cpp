/* armcc 5.04 b82 matched TU. */
/* The constructor at 0x1142E0 (FUN_001142e0) starts a thread object with a copy of the current thread's handle. The
 * static constructor at 0x619000 builds the one at 0x6A4054. No assert string names the file, so the name is a
 * placeholder. Written from the game's code. */
#include "sdk/error.h"
#include "unk_5c718c.h"

extern "C" {
extern const u32 D_006306D0; // the handle that stands for the current thread

SdkResult svcDuplicateHandle(u32* out, u32 handle);
}

Unk5C718C::Unk5C718C() {
    handle = 0;

    u32 copy = 0;

    Sdk_FatalIfFailed(svcDuplicateHandle(&copy, D_006306D0));
    handle = copy;
    unk_4 = 0;
    unk_5 = 0;
}

Unk5C718C D_006A4054;
