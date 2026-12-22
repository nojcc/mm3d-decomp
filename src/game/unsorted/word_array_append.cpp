/* armcc 5.04 b82 matched TU. */
/* FUN_005dfe88 (0x5DFE88): appends its argument to the word array at +0xC while the count at +8 is below the capacity
 * at +4. Written from the game's code. */
#include "global.h"

typedef struct Unk5DFE88 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ u16 capacity;
    /* 0x6 */ char unk_6[0x2];
    /* 0x8 */ u16 count;
    /* 0xA */ char unk_A[0x2];
    /* 0xC */ u32* data;
} Unk5DFE88;

extern "C" {

void FUN_005dfe88(Unk5DFE88* self, u32 value) {
    if (self->count < self->capacity) {
        self->data[self->count] = value;
        self->count++;
    }
}
}
