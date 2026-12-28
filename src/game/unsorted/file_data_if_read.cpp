/* armcc 5.04 b82 matched TU. */
/* FUN_00182048 (0x182048): the file's data, if it has been read. Written from the game's code. */
#include "global.h"

struct Unk182048E {
    char x[17];
    u8 busy;
};
typedef struct Unk182048F {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ void* unk_10;
} Unk182048F;

typedef struct Unk182048D {
    /* 0x00 */ char unk_00[0x38];
    /* 0x38 */ void* data;
} Unk182048D;

typedef struct Unk182048 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ void* unk_04; // what FUN_00199ec8 looks up
} Unk182048;

extern "C" {

s32 FUN_00182048(Unk182048* self, u32 index, void** out) {
    if (self == NULL) {
        *out = NULL;
        return 1;
    }
    Unk182048D* d = (Unk182048D*)((Unk182048F*)FUN_00199ec8(self->unk_04, index))->unk_10;

    if (d == NULL || d->data == NULL) {
        *out = NULL;
        return 14;
    }
    Unk182048E* e = (Unk182048E*)FUN_00199ea8(d);

    if (e == NULL || e->busy != 0) {
        *out = NULL;
        return 14;
    }
    *out = d->data;
    return 0;
}
}
