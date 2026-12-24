/* armcc 5.04 b82 matched TU. */
/* FUN_004a57a8 (0x4A57A8): clears the week event flag 63_01, then runs FUN_001fd148 on the skeleton and
 * FUN_001fdb54 on +0x8AC. Written from the game's code. */
#include "global.h"

typedef struct Unk4A57A8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x628];
    /* 0x8AC */ char unk_8AC[4];
} Unk4A57A8;

extern "C" {

void FUN_001fdb54(void* arg); // 0x1FDB54

void FUN_004a57a8(Unk4A57A8* self) {
    CLEAR_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(63, 0x01));
    FUN_001fd148(&self->skelAnime);
    FUN_001fdb54(self->unk_8AC);
}
}
