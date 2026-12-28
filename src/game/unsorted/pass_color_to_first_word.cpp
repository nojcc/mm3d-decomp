/* armcc 5.04 b82 matched TU. */
/* FUN_0020af60 (0x20AF60): passes an index and a colour on to FUN_0020af68 with the object's first word, which
 * FUN_0020af68 writes into. The object's class is not known. Written from the game's code. */
#include "global.h"

typedef struct Unk20AF60 {
    /* 0x0 */ void* unk_00;
} Unk20AF60;

extern "C" {

void FUN_0020af60(Unk20AF60* self, s32 index, const Color_RGBAf* color) {
    FUN_0020af68(self->unk_00, index, color);
}
}
