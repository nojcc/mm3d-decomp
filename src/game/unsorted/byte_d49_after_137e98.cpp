/* armcc 5.04 b82 matched TU. */
/* FUN_00134fe0 (0x134FE0): copies a 4x4 matrix into +0xC44 and sets the byte at +0xD49. Written from the game's code.
 */
#include "global.h"

typedef struct Unk134FE0 {
    /* 0x0 */ char unk_0[0xC44];
    /* 0xC44 */ Mtx44 mtx;
    /* 0xC84 */ char unk_C84[0xC5];
    /* 0xD49 */ u8 unk_D49;
} Unk134FE0;

extern "C" {

void FUN_00134fe0(Unk134FE0* self, const Mtx44* mtx) {
    FUN_00137e98(&self->mtx, mtx);
    self->unk_D49 = 1;
}
}
