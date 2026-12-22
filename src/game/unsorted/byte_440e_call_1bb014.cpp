/* armcc 5.04 b82 matched TU. */
/* FUN_0018f094 (0x18F094): calls FUN_001bb014 with its arguments when the byte at +0x440E is set. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk18F094 {
    /* 0x0 */ char unk_0[0x440E];
    /* 0x440E */ u8 unk_440E;
} Unk18F094;

extern "C" {

void FUN_001bb014(Unk18F094* self, void* a, void* b, void* c); // 0x1BB014

void FUN_0018f094(Unk18F094* self, void* a, void* b, void* c) {
    if (self->unk_440E) {
        FUN_001bb014(self, a, b, c);
    }
}
}
