/* armcc 5.04 b82 matched TU. */
/* FUN_005ffe98 (0x5FFE98): calls FUN_001b83b8 on the object at +0x178 with its argument, -1 and 0. Written from the
 * game's code. */
#include "grezzo/class_0063cef8.h"

typedef struct Unk5FFE98 {
    /* 0x0 */ char unk_0[0x178];
    /* 0x178 */ TextElement* unk_178;
} Unk5FFE98;

extern "C" {

void FUN_005ffe98(Unk5FFE98* self, s32 arg) {
    FUN_001b83b8(self->unk_178, arg, -1, 0);
}
}
