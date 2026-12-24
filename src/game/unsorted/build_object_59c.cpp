/* armcc 5.04 b82 matched TU. */
/* FUN_00111af8 (0x111AF8): allocates and builds a 0x59C-byte Unk1D7194, stores it at +0x13C and sets the
 * byte at +0x159 to 2. Written from the game's code. */
#include "global.h"
#include "unk_17f1f4.h"
#include <new>

typedef struct Unk111AF8 {
    /* 0x0 */ char unk_0[0x13C];
    /* 0x13C */ void* unk_13C;
    /* 0x140 */ char unk_140[0x19];
    /* 0x159 */ u8 unk_159;
} Unk111AF8;

extern "C" {

extern char D_00639888;
void* FUN_002ff590(u32 size, const void* tag); // 0x2FF590

void FUN_00111af8(Unk111AF8* self) {
    void* p = FUN_002ff590(0x59C, &D_00639888);

    if (p != NULL) {
        p = new (p) Unk1D7194();
    }
    self->unk_13C = p;
    self->unk_159 = 2;
}
}
