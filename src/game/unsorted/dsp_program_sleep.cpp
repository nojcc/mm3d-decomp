/* armcc 5.04 b82 matched TU. */
/* Unloads the DSP program for sleep and loads it again after, calling the registered callbacks. No assert string names
 * the file. Written from the game's code. */
#include "global.h"
#include "grezzo/result.h"
#include "unk_6a3ea4.h"

static inline void FatalIfFailed(Result result, u32 pc) {
    if (result.IsFailure()) {
        FUN_0013caf0(result.value, pc);
    }
}

static inline s32 Load(const void* component, u32 size, u16 programMask, u16 dataMask) {
    if (D_006A3EA4.session != NULL && !D_006A3EA4.loaded) {
        return DSP_LoadComponent(D_006A3EA4.session, component, size, programMask, dataMask, &D_006A3EA4.loaded);
    }
    return 0xC8A0A7FC;
}

static inline void Unload(void) {
    if (D_006A3EA4.loaded) {
        DSP_UnloadComponent(D_006A3EA4.session);
        D_006A3EA4.loaded = false;
    }
}

static inline void CallAll(void (**callbacks)(void)) {
    for (s32 i = 0; i < 8; i++) {
        if (callbacks[i] != NULL) {
            callbacks[i]();
        }
    }
}

static inline bool Sleep(void) {
    if (D_006A3EA4.loaded & ~D_006A3EA4.asleep) {
        CallAll(D_007B28C8);
        Unload();
        D_006A3EA4.asleep = true;
        return true;
    }
    return false;
}

static inline void ForceHeadphoneOut(s8 force) {
    if (D_006A3EA4.session != NULL) {
        DSP_ForceHeadphoneOut(D_006A3EA4.session, force);
    }
}

extern "C" {

void FUN_0013c9bc(void) {
    Sleep();
}

// Loads the program again, if it was unloaded for sleep.
void FUN_0013ca24(void) {
    D_006A3EA4.unk_00 = false;
    if (D_006A3EA4.asleep) {
        FatalIfFailed(Load(D_006A3EA4.component, D_006A3EA4.componentSize, D_006A3EA4.programMask, D_006A3EA4.dataMask),
                      __current_pc());
        CallAll(D_007B28E8);
        D_006A3EA4.asleep = false;
        ForceHeadphoneOut(D_006A3EA4.headphone);
    }
}

// As FUN_0013c9bc, keeping whether it unloaded the program.
void FUN_005c741c(void) {
    D_006A3EA4.unk_00 = Sleep();
}
}
