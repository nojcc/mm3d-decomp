/* armcc 5.04 b82 matched TU. */
/* FUN_006140a8 (0x6140A8): sets the word at +0x1AC to 32, copies the word at +0x1A8 to +0x2C8 and stores its argument
 * at +0x2CC. Written from the game's code. */
#include "global.h"

typedef struct Unk6140A8 {
    /* 0x000 */ char unk_000[0x1A8];
    /* 0x1A8 */ u32 unk_1A8;
    /* 0x1AC */ u32 unk_1AC;
    /* 0x1B0 */ char unk_1B0[0x118];
    /* 0x2C8 */ u32 unk_2C8;
    /* 0x2CC */ u32 unk_2CC;
} Unk6140A8;

extern "C" {

void FUN_006140a8(Unk6140A8* self, u32 value) {
    self->unk_1AC = 32;
    self->unk_2C8 = self->unk_1A8;
    self->unk_2CC = value;
}
}
