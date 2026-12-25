/* armcc 5.04 b82 matched TU. */
/* FUN_0023db30 (0x23DB30): lets go of the item once it is put away. Written from the game's code. */
#include "global.h"

struct Unk23DB30Item {
    char x[32];
    s32 (*fn)(void* a, PlayState* p);
};
typedef struct Unk23DB30 {
    /* 0x00000 */ Actor actor;
    /* 0x001F8 */ char unk_001F8[0x1DC];
    /* 0x003D4 */ Unk23DB30Item* anim;
    /* 0x003D8 */ char unk_003D8[0x38];
    /* 0x00410 */ s32 item;
    /* 0x00414 */ char unk_00414[0x119DE];
    /* 0x11DF2 */ u8 unk_11DF2;
} Unk23DB30;

extern "C" {

bool FUN_0023db30(Unk23DB30* self, PlayState* play) {
    if (self->anim->fn(&self->anim, play)) {
        FUN_001f15a0(play, (Player*)self, (void*)FUN_00240a58);
        FUN_00228f54(&self->anim, play, 0x2BA);
        self->unk_11DF2 = 0;
    }
    if (self->item == 0x2BA) {
        func_80831010((Player*)self, play);
    }
    return true;
}
}
