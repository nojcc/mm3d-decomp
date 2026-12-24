/* armcc 5.04 b82 matched TU. */
/* FUN_00389aac (0x389AAC): adds a trail that follows this point. Written from the game's code. */
#include "global.h"

struct Unk389AACTrails {
    u32 unk_00;
};
typedef struct Unk389AAC {
    /* 0x000 */ char unk_000[0x100];
    /* 0x100 */ u32 unk_100;
    /* 0x104 */ char unk_104[0x984];
    /* 0xA88 */ Unk389AACTrails unk_A88;
} Unk389AAC;

extern "C" {

void* FUN_00389aac(Unk389AAC* self, void* a, s32 unused, void* b, void* c, void* d, f32 f) {
    void* t = FUN_001efc7c(&self->unk_A88, self->unk_100);

    FUN_001e7244(t, self->unk_A88.unk_00, a, self, b, f);
    FUN_001e996c(t, c, d);
    return t;
}
}
