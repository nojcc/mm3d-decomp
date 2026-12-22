/* armcc 5.04 b82 matched TU. */
/* FUN_00107ecc (0x107ECC): calls FUN_001131e0 with the name "rom:" and its five arguments. Written from the game's
 * code. */
#include "global.h"

extern "C" {

void FUN_001131e0(const char* name, void* a, void* b, void* c, void* d, void* e); // 0x1131E0

void FUN_00107ecc(void* a, void* b, void* c, void* d, void* e) {
    FUN_001131e0("rom:", a, b, c, d, e);
}
}
