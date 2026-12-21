/* armcc 5.04 b82 matched TU. */
/* FUN_0014fcc0 returns entry `index` of the 0x4C-byte entries its object points to at +0x10; called from 0x13A16C,
 * 0x13AE34 and ScheduleScreen_FillTable. Written from the game's code; no assert string names the file. */
#include "global.h"

struct Unk14FCC0Entry {
    /* 0x00 */ char unk_00[0x4C];
};

struct Unk14FCC0 {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ Unk14FCC0Entry* entries;
};

extern "C" Unk14FCC0Entry* FUN_0014fcc0(Unk14FCC0* self, s32 index) {
    return &self->entries[index];
}
