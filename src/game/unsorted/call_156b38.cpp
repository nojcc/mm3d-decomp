/* armcc 5.04 b82 matched TU. */
/* FUN_001413e0 (0x1413E0): calls FUN_00156b38 with its five arguments. Written from the game's code. */
#include "global.h"

typedef struct Unk156B38 Unk156B38;

extern "C" {

void FUN_00156b38(Unk156B38* self, u32 arg1, u32 arg2, u32 arg3, u32 arg4); // 0x156B38

void FUN_001413e0(Unk156B38* self, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    FUN_00156b38(self, arg1, arg2, arg3, arg4);
}
}
