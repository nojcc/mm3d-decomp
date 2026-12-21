/* FUN_001272d4 (0x1272D4): false when the object at +4 (its class has no header) is NULL, else whether FUN_0015a78c
 * says it is set. Written from the game's code: no zeldaret counterpart. */
#include "global.h"

typedef struct Unk1272D4 {
    /* 0x0 */ char unk_0[0x4];
    /* 0x4 */ char* unk_4;
} Unk1272D4;

extern "C" uint32_t FUN_0015a78c(char* self);

extern "C" bool FUN_001272d4(Unk1272D4* self) {
    if (self->unk_4 == NULL) {
        return false;
    }
    return FUN_0015a78c(self->unk_4) != 0;
}
