/* FUN_001d1dcc (0x1D1DCC): for a block whose u16 type is 0x300, the address at the offset in its second word, else
 * NULL (0x1CDC1C and 0x60CDBC call it); FUN_001d1de4 (0x1D1DE4) is the same for type 0x4100 (0x1CDBB0 and 0x60CCC8
 * call it). The block's type has no header. Written from the game's code: no zeldaret
 * counterpart. */
#include "global.h"

typedef struct Unk1D1DCC {
    /* 0x0 */ u16 type;
    /* 0x2 */ char unk_2[0x2];
    /* 0x4 */ u32 offset;
} Unk1D1DCC;

extern "C" void* FUN_001d1dcc(Unk1D1DCC* self) {
    if (self->type == 0x300) {
        return (u8*)self + self->offset;
    }
    return NULL;
}

extern "C" void* FUN_001d1de4(Unk1D1DCC* self) {
    if (self->type != 0x4100) {
        return NULL;
    }
    return (u8*)self + self->offset;
}
