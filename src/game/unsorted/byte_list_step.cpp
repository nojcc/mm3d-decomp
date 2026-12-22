/* armcc 5.04 b82 matched TU. */
/* FUN_004ee1f4 (0x4EE1F4): moves the signed byte at +0xE on by one while it is below the count at +4 of the object at
 * +4 of the one at +8 less 1, and stores the byte of the list at +0 of that object it then names at +0xF. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk4EE1F4List {
    /* 0x0 */ u8* bytes;
    /* 0x4 */ s8 count;
} Unk4EE1F4List;

typedef struct Unk4EE1F4Obj {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ Unk4EE1F4List* list;
} Unk4EE1F4Obj;

typedef struct Unk4EE1F4 {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ Unk4EE1F4Obj* unk_8;
    /* 0xC */ char unk_C[0x2];
    /* 0xE */ s8 index;
    /* 0xF */ u8 value;
} Unk4EE1F4;

extern "C" {

void FUN_004ee1f4(Unk4EE1F4* self) {
    Unk4EE1F4List* list = self->unk_8->list;

    if (self->index < list->count - 1) {
        self->index++;
        self->value = list->bytes[self->index];
    }
}
}
