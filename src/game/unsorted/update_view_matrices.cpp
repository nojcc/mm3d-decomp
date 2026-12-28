/* armcc 5.04 b82 matched TU. */
/* FUN_0016fb84 (0x16FB84): updates the view's two matrices. FUN_005b4b4c (0x5B4B4C): sets
 * the matrix at +0x1DC from a view matrix, as FUN_0016fb84 does with its own. Written from the game's code. */
#include "global.h"

typedef struct Unk16FB84 {
    /* 0x000 */ char unk_000[0x28];
    /* 0x028 */ Vec3f a;
    /* 0x034 */ Vec3f b;
    /* 0x040 */ Vec3f c;
    /* 0x04C */ char unk_04C[0x4];
    /* 0x050 */ Vec3f d;
    /* 0x05C */ Vec3f e;
    /* 0x068 */ Vec3f f;
    /* 0x074 */ char unk_074[0x108];
    /* 0x17C */ MtxF view;
    /* 0x1AC */ MtxF view2;
    /* 0x1DC */ MtxF rot;
} Unk16FB84;

extern "C" {

s32 FUN_0016fb84(Unk16FB84* self) {
    FUN_001b62a4(&self->view, &self->a, &self->c, &self->b);
    FUN_001b62a4(&self->view2, &self->d, &self->f, &self->e);
    FUN_001fe8a0(&self->rot, &self->view);
    self->rot.mf[2][3] = 0.0f;
    self->rot.mf[1][3] = 0.0f;
    self->rot.mf[0][3] = 0.0f;
    FUN_001e0064(&self->rot, &self->rot);
    FUN_00170514(self);
    return 1;
}

void FUN_005b4b4c(Unk16FB84* self, const MtxF* view) {
    FUN_001fe8a0(&self->rot, view);
    self->rot.mf[2][3] = 0.0f;
    self->rot.mf[1][3] = 0.0f;
    self->rot.mf[0][3] = 0.0f;
    FUN_001e0064(&self->rot, &self->rot);
}
}
