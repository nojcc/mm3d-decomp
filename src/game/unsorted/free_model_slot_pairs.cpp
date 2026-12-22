/* armcc 5.04 b82 matched TU. */
/* FUN_004095ec (0x4095EC): frees the model slots at +0x208 and +0x20C. FUN_00409768 (0x409768): frees the model
 * slots at +0x20C and +0x210. FUN_00451764 (0x451764): frees the model slots at +0x204 and +0x200. Written from the
 * game's code. */
#include "global.h"

extern "C" {

void FUN_004d196c(void* owner, ...); // 0x4D196C

void FUN_004095ec(u8* self) {
    FUN_004d196c(self, self + 0x208, self + 0x20C, NULL);
}

void FUN_004d196c(void* owner, ...); // 0x4D196C

void FUN_00409768(u8* self) {
    FUN_004d196c(self, self + 0x20C, self + 0x210, NULL);
}

void FUN_004d196c(void* owner, ...); // 0x4D196C

void FUN_00451764(u8* self) {
    FUN_004d196c(self, self + 0x204, self + 0x200, NULL);
}
}
