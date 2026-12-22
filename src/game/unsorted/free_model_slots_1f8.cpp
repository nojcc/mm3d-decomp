/* armcc 5.04 b82 matched TU. */
/* FUN_0044e174 (0x44E174): frees the model slots at +0x1F8 and +0x1FC, one at a time. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_004d196c(void* owner, ...); // 0x4D196C

void FUN_0044e174(u8* self) {
    FUN_004d196c(self, self + 0x1F8, NULL);
    FUN_004d196c(self, self + 0x1FC, NULL);
}
}
