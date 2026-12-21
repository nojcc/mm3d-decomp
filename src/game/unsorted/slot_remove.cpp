/* armcc 5.04 b82 matched TU. */
/* FUN_005dfeb0: clears the first of the object's slot pointers (array at +0x10, capacity u16 at +0x6) that equals
 * `item` and decrements its u16 count at +0xA; called from FUN_005db6dc and 0x5DFD80. Written from the game's code;
 * no assert string names the file. */
#include "global.h"

struct Unk5DFEB0 {
    /* 0x00 */ char unk_00[0x6];
    /* 0x06 */ u16 capacity;
    /* 0x08 */ char unk_08[0x2];
    /* 0x0A */ u16 count;
    /* 0x0C */ char unk_0C[0x4];
    /* 0x10 */ void** slots;
};

extern "C" void FUN_005dfeb0(Unk5DFEB0* self, void* item) {
    u32 i;

    for (i = 0; i < self->capacity; i++) {
        if (self->slots[i] == item) {
            self->slots[i] = NULL;
            self->count--;
            return;
        }
    }
}
