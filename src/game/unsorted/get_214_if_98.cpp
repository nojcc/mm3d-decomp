/* FUN_00198b5c (0x198B5C): the word at +0x214 of an object whose class has no header when its byte at +0x98 is set,
 * else NULL (0x1391A8 and 0x1BFD84 call it). Written from the game's code: no zeldaret counterpart. */
#include "global.h"

typedef struct Unk198B5C {
    /* 0x000 */ char unk_000[0x98];
    /* 0x098 */ u8 unk_098;
    /* 0x099 */ char unk_099[0x17B];
    /* 0x214 */ void* unk_214;
} Unk198B5C;

extern "C" void* FUN_00198b5c(Unk198B5C* self) {
    if (self->unk_098) {
        return self->unk_214;
    }
    return NULL;
}
