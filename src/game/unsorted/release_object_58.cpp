/* armcc 5.04 b82 matched TU. */
/* FUN_0060a194 (0x60A194): sets the word at +8 of the object at +0x58 to -1 and frees it, when there is one, and clears
 * the pointer; returns its argument. Written from the game's code. */
#include "global.h"

typedef struct Unk60A194Obj {
    /* 0x0 */ char unk_0[0x8];
    /* 0x8 */ s32 unk_8;
} Unk60A194Obj;

typedef struct Unk60A194 {
    /* 0x0 */ char unk_0[0x58];
    /* 0x58 */ Unk60A194Obj* unk_58;
} Unk60A194;

extern "C" {

void FUN_00300234(void* p); // 0x300234

Unk60A194* FUN_0060a194(Unk60A194* self) {
    if (self->unk_58 != NULL) {
        self->unk_58->unk_8 = -1;
        if (self->unk_58 != NULL) {
            FUN_00300234(self->unk_58);
        }
        self->unk_58 = NULL;
    }
    return self;
}
}
