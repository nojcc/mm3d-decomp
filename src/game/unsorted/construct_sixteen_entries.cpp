/* armcc 5.04 b82 matched TU. */
/* FUN_00109dd8 (0x109DD8): constructor: stores its vtable and clears its count and its sixteen entries. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk109DD8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ char unk_004[0x800];
    /* 0x804 */ s32 entries[16];
    /* 0x844 */ s32 count;
} Unk109DD8;

extern "C" {

Unk109DD8* FUN_00109dd8(Unk109DD8* self) {
    self->count = 0;
    self->vtable = &D_0063CD48;
    self->entries[0] = 0;
    self->entries[1] = 0;
    self->entries[2] = 0;
    self->entries[3] = 0;
    self->entries[4] = 0;
    self->entries[5] = 0;
    self->entries[6] = 0;
    self->entries[7] = 0;
    self->entries[8] = 0;
    self->entries[9] = 0;
    self->entries[10] = 0;
    self->entries[11] = 0;
    self->entries[12] = 0;
    self->entries[13] = 0;
    self->entries[14] = 0;
    self->entries[15] = 0;
    return self;
}
}
