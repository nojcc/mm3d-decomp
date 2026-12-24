/* armcc 5.04 b82 matched TU. */
/* FUN_00151f6c, FUN_00151fa8 and FUN_001d04a8 (0x151F6C, 0x151FA8, 0x1D04A8): restart and stop the sound frames, and
 * wait for the next one. FUN_001d9918 (0x1D9918) returns the output mode. The file defines their state and event: the
 * code reaches one from the other's address. No assert string names the file, so the name is a placeholder. Written
 * from the game's code. */
#include "global.h"
#include "sdk/time.h"
#include "unk_6a405c.h"
#include "unk_voices.h"

// A data synchronisation barrier.
static inline void DataSyncBarrier(void) {
    u32 zero = 0;

    __asm {
        MCR p15, 0, zero, c7, c10, 4
    }
}

extern "C" {

Unk6A405C D_006A405C;
OsLightEvent D_006A4064;

void FUN_00151f6c(void) {
    if (D_006A405C.active & D_006A405C.stopped) {
        D_006A405C.sleeping = true;
        D_006A405C.stopped = false;
        D_006A405C.stopping = false;
        DataSyncBarrier();
        FUN_0017a900(&D_006A4064);
    }
}

void FUN_00151fa8(void) {
    if (D_006A405C.active & ~D_006A405C.stopped) {
        FUN_0017a7f8(&D_006A4064, true);
        D_006A405C.stopping = true;
        FUN_0016332c(&D_007C1754, true);
        D_006A405C.stopped = true;
    }
}

void FUN_001d04a8(void) {
    if (D_006A405C.stopping) {
        if (FUN_001d0868(&D_007C1754, 9776000)) {
            FUN_001d0760(&D_007C1754);
            D_006A405C.unk_5 = 0;
            return;
        }
        D_006A405C.stopped = true;
    }
    if (D_006A405C.stopped) {
        FUN_0017a82c(&D_006A4064);
        FUN_0016209c(&D_006A4064);
    }
    if (D_006A405C.sleeping) {
        FUN_00151b7c(4888000);
        return;
    }
    FUN_001d08f0(&D_007C1754);
    FUN_001d0760(&D_007C1754);
    D_006A405C.unk_5 = 0;
}

s32 FUN_001d9918(void) {
    return D_006A405C.mode;
}
}
