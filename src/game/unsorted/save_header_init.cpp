/* armcc 5.04 b82 matched TU. */
/* FUN_001b3840 (0x1B3840): writes a save file's header: the size 0x13618 (docs/save.md) and then the magic "MJR" and
 * version 8 (callers Play_SaveAtStatue, 0x188114 and 0x592520). Likely the 8 bytes at gCommonData+0 that
 * include/z3Dsave.h leaves as unk_00000. Written from the game's code: no zeldaret counterpart. No assert string names
 * the file, so the name is a placeholder. */
#include "global.h"

typedef struct Unk1B3840 {
    /* 0x0 */ char magic[3];
    /* 0x3 */ u8 version;
    /* 0x4 */ u32 size;
} Unk1B3840;

extern "C" void FUN_001b3840(Unk1B3840* header) {
    header->size = 0x13618;
    header->magic[0] = 'M';
    header->magic[1] = 'J';
    header->magic[2] = 'R';
    header->version = 8;
}
