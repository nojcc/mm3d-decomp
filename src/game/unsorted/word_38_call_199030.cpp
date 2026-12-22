/* armcc 5.04 b82 matched TU. */
/* FUN_001807b8 (0x1807B8): returns -1 when the word at +0x38 is 0, and otherwise what FUN_00199030 returns for it with
 * 1 and its argument. Written from the game's code. */
#include "global.h"

typedef struct Unk1807B8 {
    /* 0x0 */ char unk_0[0x38];
    /* 0x38 */ void* unk_38;
} Unk1807B8;

extern "C" {

s32 FUN_00199030(void* p, s32 a, void* b); // 0x199030

s32 FUN_001807b8(Unk1807B8* self, void* arg) {
    if (self->unk_38 == NULL) {
        return -1;
    }
    return FUN_00199030(self->unk_38, 1, arg);
}
}
