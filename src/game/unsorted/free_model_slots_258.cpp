/* armcc 5.04 b82 matched TU. */
/* FUN_004a9968 (0x4A9968): frees the model slots at +0x258, +0x25C and +0x260. Written from the game's code. */
#include "global.h"

extern "C" {

void FUN_004d196c(void* owner, ...); // 0x4D196C

void FUN_004a9968(u8* self) {
    FUN_004d196c(self, self + 0x258, self + 0x25C, self + 0x260, NULL);
}
}
