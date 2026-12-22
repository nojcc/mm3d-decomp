/* armcc 5.04 b82 matched TU. */
/* FUN_00134fe0 (0x134FE0): calls FUN_00137e98 on +0xC44 and sets the byte at +0xD49. Written from the game's code. */
#include "global.h"

typedef struct Unk134FE0 {
    /* 0x0 */ char unk_0[0xC44];
    /* 0xC44 */ u32 unk_C44;
    /* 0xC48 */ char unk_C48[0x101];
    /* 0xD49 */ u8 unk_D49;
} Unk134FE0;

extern "C" {

void FUN_00137e98(void* a, ...); // 0x137E98

void FUN_00134fe0(Unk134FE0* self) {
    FUN_00137e98(&self->unk_C44);
    self->unk_D49 = 1;
}
}
