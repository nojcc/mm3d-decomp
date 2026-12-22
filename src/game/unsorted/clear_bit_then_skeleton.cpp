/* armcc 5.04 b82 matched TU. */
/* FUN_004a57a8 (0x4A57A8): clears bit 0 of the byte at +0x28F of D_007761D8, then runs FUN_001fd148 on the skeleton and
 * FUN_001fdb54 on +0x8AC. Written from the game's code. */
#include "global.h"

typedef struct Unk4A57A8Global {
    /* 0x000 */ char unk_000[0x28F];
    /* 0x28F */ u8 unk_28F;
} Unk4A57A8Global;

typedef struct Unk4A57A8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x628];
    /* 0x8AC */ char unk_8AC[4];
} Unk4A57A8;

extern "C" {

extern Unk4A57A8Global D_007761D8;
void FUN_001fdb54(void* arg); // 0x1FDB54

void FUN_004a57a8(Unk4A57A8* self) {
    D_007761D8.unk_28F &= 0xFE;
    FUN_001fd148(&self->skelAnime);
    FUN_001fdb54(self->unk_8AC);
}
}
