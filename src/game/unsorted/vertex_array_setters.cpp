/* armcc 5.04 b82 matched TU. */
/* Two setters of the object 0x5E17F8 fills with defaults: FUN_005e1ae4 (0x5E1AE4) sets its first array and the count of
 * its entries, FUN_005e17b8 (0x5E17B8) its indices and their count. Written from the game's code; no assert string
 * names the file. */
#include "global.h"

typedef struct Unk5E17F8 {
    /* 0x00 */ const void* entries;
    /* 0x04 */ char unk_04[0x8];
    /* 0x0C */ s32 entryCount;
    /* 0x10 */ const u16* indices;
    /* 0x14 */ s32 indexCount;
} Unk5E17F8;

extern "C" {

void FUN_005e1ae4(Unk5E17F8* self, const void* entries, s32 count) {
    self->entries = entries;
    self->entryCount = count;
}

void FUN_005e17b8(Unk5E17F8* self, const u16* indices, s32 count) {
    self->indices = indices;
    self->indexCount = count;
}
}
