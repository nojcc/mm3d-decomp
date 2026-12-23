/* armcc 5.04 b82 matched TU. */
/* FUN_0030bdb8 (0x30BDB8): sets the timers and floats of a state and the function at +0xB68. Written from the game's
 * code. */
#include "global.h"

typedef void (*Unk30BDB8Func)(struct Unk30BDB8*, PlayState*);

typedef struct Unk30BDB8 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x970];
    /* 0xB68 */ Unk30BDB8Func actionFunc;
    /* 0xB6C */ char unk_B6C[0x20];
    /* 0xB8C */ s16 unk_B8C;
    /* 0xB8E */ char unk_B8E[0x1E];
    /* 0xBAC */ s16 unk_BAC;
    /* 0xBAE */ char unk_BAE[0x46];
    /* 0xBF4 */ f32 unk_BF4;
    /* 0xBF8 */ f32 unk_BF8;
} Unk30BDB8;

extern "C" {

void FUN_0030bdb8(Unk30BDB8* self) {
    self->unk_BF4 = 10.0f;
    self->unk_BF8 = 30.0f;
    self->unk_B8C = 4;
    self->unk_BAC = 0;
    self->actionFunc = FUN_0056de74;
}
}
