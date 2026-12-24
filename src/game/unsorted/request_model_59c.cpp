/* armcc 5.04 b82 matched TU. */
/* FUN_005a1c1c (0x5A1C1C): makes the model of a new request, or keeps the request's index unless it is the current one.
 * Written from the game's code. */
#include "global.h"
#include "unk_17f1f4.h"
#include <new>

typedef struct Unk5A1C1C {
    /* 0x000 */ char unk_000[0x13C];
    /* 0x13C */ void* unk_13C;
    /* 0x140 */ char unk_140[0x16];
    /* 0x156 */ u8 unk_156;
    /* 0x157 */ u8 unk_157;
    /* 0x158 */ char unk_158[0x1];
    /* 0x159 */ u8 unk_159;
} Unk5A1C1C;

extern "C" {

void FUN_005a1c1c(Unk5A1C1C* self, s32 index) {
    switch (self->unk_159) {
        case 0: {
            void* p = FUN_002ff590(0x59C, &D_00639888);

            if (p != NULL) {
                p = new (p) Unk1D7194();
            }
            self->unk_13C = p;
            self->unk_159 = 2;
            break;
        }
        case 1:
            self->unk_157 = index;
            break;
        case 2:
            if (self->unk_156 != (u8)index) {
                self->unk_157 = index;
            }
            break;
    }
}
}
