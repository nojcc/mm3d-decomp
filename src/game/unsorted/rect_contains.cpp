/* armcc 5.04 b82 matched TU. */
/* FUN_00610ae8 (0x610AE8): whether a point lies in a rectangle, if the flag the last argument picks is set. Called
 * from slots of the classes at 0x639E84 and 0x63C0E8. Written from the game's code: no zeldaret counterpart. No assert
 * string names the file, so the name is a placeholder. */
#include "global.h"

// The object FUN_00610ae8 tests. Its class is not known; the fields are the ones it reads.
struct Unk610AE8 {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ u16 x;
    /* 0x16 */ u16 y;
    /* 0x18 */ char unk_18[0x4];
    /* 0x1C */ u16 unk_1C;
    /* 0x1E */ u16 unk_1E;
    /* 0x20 */ u16 unk_20;
    /* 0x22 */ char unk_22[0x4];
    /* 0x26 */ u16 unk_26;
};

extern "C" {

bool FUN_00610ae8(Unk610AE8* self, u32 x, u32 y, u32 width, u32 height, s32 flag) {
    switch (flag) {
        case 0:
            if (self->unk_1C == 0) {
                return false;
            }
            break;
        case 1:
            if (self->unk_1E == 0) {
                return false;
            }
            break;
        case 2:
            if (self->unk_20 == 0) {
                return false;
            }
            break;
        case 3:
            if (self->unk_26 == 0) {
                return false;
            }
            break;
    }
    return self->x >= x && x + width >= self->x && self->y >= y && y + height >= self->y;
}
}
