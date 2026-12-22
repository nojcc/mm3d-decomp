/* armcc 5.04 b82 matched TU. */
/* FUN_00145d48 (0x145D48): calls FUN_00155014 on the object at +0x18 and returns its argument. Written from the game's
 * code. */
#include "global.h"

extern "C" {

void FUN_00155014(void* self); // 0x155014

u8* FUN_00145d48(u8* self) {
    FUN_00155014(self + 0x18);
    return self;
}
}
