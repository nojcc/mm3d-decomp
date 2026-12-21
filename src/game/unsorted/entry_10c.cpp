/* FUN_005d79f0 (0x5D79F0): the address of 2-byte entry index of the 16 at +0x10C of an object whose class has no
 * header, or NULL past the end (the index is not checked below 0). Written from the game's code: no zeldaret
 * counterpart. */
#include "global.h"

typedef struct Unk5D79F0 {
    /* 0x000 */ char unk_000[0x10C];
    /* 0x10C */ u16 unk_10C[16];
} Unk5D79F0;

extern "C" u16* FUN_005d79f0(Unk5D79F0* self, s32 index) {
    if (index < 16) {
        return &self->unk_10C[index];
    }
    return NULL;
}
