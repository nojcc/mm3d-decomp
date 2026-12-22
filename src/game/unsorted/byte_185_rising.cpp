/* armcc 5.04 b82 matched TU. */
/* FUN_00169ac0 (0x169AC0): calls FUN_0017e218 on the word at +0x180 when the byte at +0x185 goes from 0 to set, and
 * stores its argument there. Written from the game's code. */
#include "global.h"

typedef struct Unk169AC0 {
    /* 0x0 */ char unk_0[0x180];
    /* 0x180 */ void* unk_180;
    /* 0x184 */ char unk_184[0x1];
    /* 0x185 */ u8 unk_185;
} Unk169AC0;

extern "C" {

void FUN_0017e218(void* p); // 0x17E218

void FUN_00169ac0(Unk169AC0* self, u8 value) {
    if (self->unk_185 == 0 && value != 0) {
        FUN_0017e218(self->unk_180);
    }
    self->unk_185 = value;
}
}
