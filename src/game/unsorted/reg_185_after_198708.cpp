/* armcc 5.04 b82 matched TU. */
/* FUN_001bb118 (0x1BB118): calls FUN_00198708 on itself, stores its second argument in the byte at +0x19 and sets
 * register 185 to 1. Written from the game's code. */
#include "global.h"

typedef struct Unk1BB118 {
    /* 0x0 */ char unk_0[0x19];
    /* 0x19 */ u8 unk_19;
} Unk1BB118;

extern "C" {

void FUN_001bb118(Unk1BB118* self, u8 value) {
    FUN_00198708(self);
    self->unk_19 = value;
    gRegEditor->data[185] = 1;
}
}
