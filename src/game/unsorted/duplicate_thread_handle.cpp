/* armcc 5.04 b82 matched TU. */
/* FUN_001142e0 (0x1142E0): starts a thread object with a copy of the current thread's handle. No assert string names
 * the file, so the name is a placeholder. Written from the game's code. */
#include "global.h"
#include "sdk/error.h"

typedef struct Unk1142E0 {
    /* 0x0 */ u32 handle;
    /* 0x4 */ u8 unk_4;
    /* 0x5 */ u8 unk_5;
} Unk1142E0;

extern "C" {
extern const u32 D_006306D0; // the handle that stands for the current thread

SdkResult svcDuplicateHandle(u32* out, u32 handle);

Unk1142E0* FUN_001142e0(Unk1142E0* self) {
    self->handle = 0;

    u32 handle = 0;

    Sdk_FatalIfFailed(svcDuplicateHandle(&handle, D_006306D0));
    self->handle = handle;
    self->unk_4 = 0;
    self->unk_5 = 0;
    return self;
}
}
