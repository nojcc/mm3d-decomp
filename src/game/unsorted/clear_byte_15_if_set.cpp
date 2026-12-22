/* armcc 5.04 b82 matched TU. */
/* FUN_001110f4 (0x1110F4): clears the byte at +0x15 of its argument when the argument is not null (Graph_DrawFrame
 * calls it). Written from the game's code. */
#include "global.h"

typedef struct Unk1110F4 {
    /* 0x00 */ char unk_00[0x15];
    /* 0x15 */ u8 unk_15;
} Unk1110F4;

extern "C" {

void FUN_001110f4(Unk1110F4* self) {
    if (self != NULL) {
        self->unk_15 = false;
    }
}
}
