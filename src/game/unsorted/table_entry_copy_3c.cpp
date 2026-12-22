/* armcc 5.04 b82 matched TU. */
/* FUN_001992d8 (0x1992D8): looks up the entry for its second argument in the block at +0x3C and copies its first two
 * words and its data address to its third argument; whether there was one. Written from the game's code. */
#include "global.h"

typedef struct Unk1BD4CC Unk1BD4CC;

typedef struct Unk1992D8Entry {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ char unk_8[0x4];
    /* 0xC */ u32 offset;
} Unk1992D8Entry;

typedef struct Unk1992D8Out {
    /* 0x0 */ u32 unk_0;
    /* 0x4 */ u32 unk_4;
    /* 0x8 */ u8* data;
} Unk1992D8Out;

typedef struct Unk1992D8 {
    /* 0x0 */ char unk_0[0x3C];
    /* 0x3C */ Unk1BD4CC* table;
} Unk1992D8;

extern "C" {

void* FUN_001bd534(Unk1BD4CC* self, u32 id); // 0x1BD534

bool FUN_001992d8(Unk1992D8* self, u32 id, Unk1992D8Out* out) {
    Unk1992D8Entry* entry = (Unk1992D8Entry*)FUN_001bd534(self->table, id);

    if (entry == NULL) {
        return false;
    }
    out->unk_0 = entry->unk_0;
    out->unk_4 = entry->unk_4;
    out->data = (u8*)entry + entry->offset;
    return true;
}
}
