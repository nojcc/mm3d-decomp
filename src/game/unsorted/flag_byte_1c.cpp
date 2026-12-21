/* armcc 5.04 b82 matched TU. */
/* FUN_005a1720 (0x5A1720): sets or clears bit 0 of the byte at +0x1C of its object (callers 0x5BC8AC, 0x5BD9D8 and
 * 0x5C0620; no header has the class). Written from the game's code: no zeldaret counterpart. No assert string names
 * the file, so the name is a placeholder. */
#include "global.h"

typedef struct Unk5A1720 {
    /* 0x00 */ char unk_00[0x1C];
    /* 0x1C */ u8 flags;
} Unk5A1720;

extern "C" void FUN_005a1720(Unk5A1720* self, s32 set) {
    if (set) {
        self->flags |= 1;
    } else {
        self->flags &= ~1;
    }
}
