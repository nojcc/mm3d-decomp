/* armcc 5.04 b82 matched TU. */
/* FUN_00231ac8 (0x231AC8): the first halfword of entry N (8 bytes each) of the table at 0x622E38. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk622E38Entry {
    /* 0x0 */ u16 unk_0;
    /* 0x2 */ char unk_2[0x6];
} Unk622E38Entry;

extern "C" {

extern Unk622E38Entry D_00622E38[];

u16 FUN_00231ac8(s32 index) {
    return D_00622E38[index].unk_0;
}
}
