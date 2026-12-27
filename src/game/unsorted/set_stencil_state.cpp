/* armcc 5.04 b82. FUN_005ebe90 is NON_MATCHING: see the comment on it. */
/* FUN_005ebe90 (0x5EBE90): sets the stencil test and its three operations from this description. Written from the
 * game's code. */
#include "global.h"

typedef struct Unk5EBE90I {
    /* 0x00 */ u32 a;
    /* 0x04 */ char tex[4];
    /* 0x08 */ char unk_08[0x20];
    /* 0x28 */ u8 b;
    /* 0x29 */ u8 c;
    /* 0x2A */ u8 d;
    /* 0x2C */ u16 e;
    /* 0x2E */ u16 f;
    /* 0x30 */ u16 g;
    /* 0x32 */ u16 h;
} Unk5EBE90I;

typedef struct Unk5EBE90 {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ u8 a;
    /* 0x15 */ u8 b;
    /* 0x16 */ u8 c;
    /* 0x17 */ u8 d;
    /* 0x18 */ u8 e;
    /* 0x19 */ u8 f;
    /* 0x1A */ u8 g;
    /* 0x1B */ u8 h;
} Unk5EBE90;

extern "C" {

#ifdef NON_MATCHING
// About 22 words off. It matches with the test and the operations set in two helpers that nothing shows the game has,
// which is steering (CONTRIBUTING section 6).
void FUN_005ebe90(Unk5EBE90* self, const Unk5EBE90I* in) {
    FUN_005ebf4c(self, (char*)in->tex);
    self->a = in->b;
    self->b = FUN_00195028(in->e);
    self->c = in->c;
    self->d = in->d;
    self->e = FUN_001950c8(in->f);
    self->f = FUN_001950c8(in->g);
    self->g = FUN_001950c8(in->h);
    self->h = 255;
}
#endif
}
