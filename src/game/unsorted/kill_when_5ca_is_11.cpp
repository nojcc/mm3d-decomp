/* armcc 5.04 b82 matched TU. */
/* FUN_004eaf94 (0x4EAF94): kills the actor when the byte at +0x5CA of the object at +0x4A8 is 11. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk4EAF94Obj {
    /* 0x0 */ char unk_0[0x5CA];
    /* 0x5CA */ u8 unk_5CA;
} Unk4EAF94Obj;

typedef struct Unk4EAF94 {
    /* 0x0 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x2B0];
    /* 0x4A8 */ Unk4EAF94Obj* unk_4A8;
} Unk4EAF94;

extern "C" {

void FUN_004eaf94(Unk4EAF94* self) {
    if (self->unk_4A8->unk_5CA == 11) {
        Actor_Kill(&self->actor);
    }
}
}
