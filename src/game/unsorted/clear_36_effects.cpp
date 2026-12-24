/* armcc 5.04 b82 matched TU. */
/* FUN_0014f2ec (0x14F2EC): clears the scene's 36 effects, and adds the first. Written from the game's code. */
#include "global.h"

struct Unk14F2ECE {
    u16 id;
    char x[2];
    u32 a, b;
    char y[160];
};
struct Unk14F2EC {
    u8 a, b, c, d;
    Unk14F2ECE e[36];
};
typedef struct Unk14F2ECP {
    /* 0x0000 */ char unk_0000[0xCB1C];
    /* 0xCB1C */ char unk_CB1C[4];
} Unk14F2ECP;

extern "C" {

void FUN_0014f2ec(Unk14F2ECP* play, Unk14F2EC* self) {
    s32 i;

    self->a = 0;
    self->b = 0;
    self->c = 0;
    self->d = 0;
    for (i = 0; i < 36; i++) {
        self->e[i].id = 0;
        self->e[i].b = 0;
        self->e[i].a = 0;
    }
    self->c = FUN_00160a08(play->unk_CB1C, self, 1);
}
}
