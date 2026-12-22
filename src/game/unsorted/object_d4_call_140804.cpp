/* armcc 5.04 b82 matched TU. */
/* FUN_00616ab0 (0x616AB0): calls FUN_00140804 on +0xD4 of what FUN_001d6f7c returns, when it returns something. Written
 * from the game's code. */
#include "grezzo/class_0063ba7c.h"

extern "C" {

void FUN_00140804(u32* p); // 0x140804

void FUN_00616ab0(void) {
    Unk1D6F7C* p = FUN_001d6f7c();

    if (p != NULL) {
        FUN_00140804(&p->unk_D4);
    }
}
}
