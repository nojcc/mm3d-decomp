/* armcc 5.04 b82 matched TU. */
/* FUN_00180828 (0x180828): clears a word, a halfword and a byte (+0x0, +0x4, +0x6); Unk7CE458's constructor calls it
 * on its member at +0x38, and Unk7CE458::PlaySfx and 0x3C9FA8 call it too. Written from the game's code: no zeldaret
 * counterpart. No assert string names the file, so the name is a placeholder. */
#include "global.h"

typedef struct Unk180828 {
    /* 0x0 */ s32 unk_0;
    /* 0x4 */ s16 unk_4;
    /* 0x6 */ u8 unk_6;
} Unk180828;

extern "C" void FUN_00180828(Unk180828* self) {
    self->unk_0 = 0;
    self->unk_4 = 0;
    self->unk_6 = 0;
}
