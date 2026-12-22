/* armcc 5.04 b82 matched TU. */
/* FUN_00601b64 (0x601B64): sets the frame of the item icon at +0x1C0 of the object in slot N of the pointer array at
 * +0x188. Written from the game's code. */
#include "global.h"

typedef struct Unk601B64Obj {
    /* 0x0 */ char unk_0[0x1C0];
    /* 0x1C0 */ ItemIcon* icon;
} Unk601B64Obj;

typedef struct Unk601B64 {
    /* 0x0 */ char unk_0[0x188];
    /* 0x188 */ Unk601B64Obj* unk_188[1];
} Unk601B64;

extern "C" {

void FUN_00601b64(Unk601B64* self, s32 index, s32 frame) {
    ItemIcon_SetFrame(self->unk_188[index]->icon, frame);
}
}
