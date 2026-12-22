/* armcc 5.04 b82 matched TU. */
/* FUN_00616ab0 (0x616AB0): calls FUN_00140804 on +0xD4 of what FUN_001d6f7c returns, when it returns something. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk616AB0 {
    /* 0x00 */ char unk_00[0xD4];
    /* 0xD4 */ u32 unk_D4;
} Unk616AB0;

extern "C" {

u32 FUN_001d6f7c(void);    // 0x1D6F7C
void FUN_00140804(u32* p); // 0x140804

void FUN_00616ab0(void) {
    Unk616AB0* p = (Unk616AB0*)FUN_001d6f7c();

    if (p != NULL) {
        FUN_00140804(&p->unk_D4);
    }
}
}
