/* armcc 5.04 b82 matched TU. */
/* FUN_0017ea60 (0x17EA60): returns the word at +0x1A8 of its array entry the message manager's index at +0x28 picks.
 * Written from the game's code. */
#include "global.h"

typedef struct Unk17EA60 {
    /* 0x0 */ char unk_0[0x1A8];
    /* 0x1A8 */ u32 unk_1A8[1];
} Unk17EA60;

extern "C" {

u32 FUN_0017ea60(Unk17EA60* self) {
    return self->unk_1A8[MessageMgr_Get()->unk_028];
}
}
