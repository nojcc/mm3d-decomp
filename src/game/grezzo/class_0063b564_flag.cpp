/* armcc 5.04 b82 matched TU. */
/* FUN_005d62c4 (include/grezzo/class_0063b564.h): stores a node's flag in the s8 at 0x17 of the object the node keeps
 * at 0x1A8 and, when it changes, sets bit 1 of the halfword at 0x20. Written from the game's code; no assert string
 * names the file. */
#include "grezzo/class_0063b564.h"

struct Unk5D62C4 {
    /* 0x00 */ char unk_00[0x17];
    /* 0x17 */ s8 flag;
    /* 0x18 */ char unk_18[0x8];
    /* 0x20 */ u16 dirtyFlags;
};

void FUN_005d62c4(void* obj, s8 flag) {
    Unk5D62C4* self = (Unk5D62C4*)obj;

    if (self->flag != flag) {
        self->flag = flag;
        self->dirtyFlags |= 2;
    }
}
