/* armcc 5.04 b82 matched TU. */
/* FUN_002ed188 (0x2ED188): moves the word at +0xC down by its second argument within the mask of its third, and returns
 * it (BgCheck_Allocate calls it). Written from the game's code. */
#include "global.h"

typedef struct Unk2ED188 {
    /* 0x0 */ char unk_0[0xC];
    /* 0xC */ u32 unk_C;
} Unk2ED188;

extern "C" {

u32 FUN_002ed188(Unk2ED188* self, u32 size, u32 mask) {
    self->unk_C = ((self->unk_C & mask) - size) & mask;
    return self->unk_C;
}
}
