/* armcc 5.04 b82 matched TU. */
/* FUN_00616ad0 (0x616AD0): when D_006A3A48.unk_04 is set, calls FUN_0017a82c and FUN_00192bdc on its parts at +0xE0
 * and +0xD4. Written from the game's code. */
#include "global.h"

typedef struct Unk616AD0 {
    /* 0x00 */ char unk_00[0xD4];
    /* 0xD4 */ char unk_D4[0xC];
    /* 0xE0 */ char unk_E0[0x4];
} Unk616AD0;

extern "C" {

void FUN_00616ad0(void) {
    Unk616AD0* obj = (Unk616AD0*)FUN_001d6f7c();

    if (obj == NULL) {
        return;
    }
    char* unk_D4 = obj->unk_D4;
    FUN_0017a82c(obj->unk_E0);
    FUN_00192bdc(unk_D4);
}
}
