/* FUN_00167ad4 (0x167AD4): stores count - 1 at +8 for the modes 1, 2, 4 and 5, else 0, testing 3 and 0 first as the
 * game does (0x17DB80 and 0x1F1EBC call it; the class has no header). Written from the game's code: no zeldaret
 * counterpart. */
#include "global.h"

typedef struct Unk167AD4 {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ s32 unk_8;
} Unk167AD4;

extern "C" void FUN_00167ad4(Unk167AD4* self, s32 mode, s32 count) {
    if (mode == 3 || mode == 0) {
        self->unk_8 = 0;
    } else if (mode == 1 || mode == 2 || mode == 4 || mode == 5) {
        self->unk_8 = count - 1;
    } else {
        self->unk_8 = 0;
    }
}
