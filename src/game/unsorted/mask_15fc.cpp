/* armcc 5.04 b82 matched TU. */
/* FUN_004de2d8 (0x4DE2D8): the word at +0x15FC masked with its second argument. Written from the game's code. */
#include "global.h"

typedef struct Unk4DE2D8 {
    /* 0x0 */ char unk_0[0x15FC];
    /* 0x15FC */ u32 unk_15FC;
} Unk4DE2D8;

extern "C" {

u32 FUN_004de2d8(Unk4DE2D8* self, u32 mask) {
    return self->unk_15FC & mask;
}
}
