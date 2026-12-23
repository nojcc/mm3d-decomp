/* armcc 5.04 b82 matched TU. */
/* FUN_003b8a70 (0x3B8A70): moves the limb 0 by an offset of the actor. FUN_00375510 (0x375510): moves the limb 0 up,
 * or only at one value of the play state while a flag is set. FUN_00327314 (0x327314): moves the limb 28 by an
 * offset unless the state is 13. Written from the game's code. */
#include "global.h"

typedef struct Unk3B8A70 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x96];
    /* 0x28E */ s16 unk_28E;
} Unk3B8A70;

typedef struct Unk375510 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x572];
    /* 0x76A */ u8 unk_76A;
} Unk375510;

typedef struct Unk327314 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xC60];
    /* 0xE58 */ u16 unk_E58;
    /* 0xE5A */ char unk_E5A[0x6A];
    /* 0xEC4 */ Vec3f unk_EC4;
} Unk327314;

extern "C" {

static inline void Mtx_Translate(MtxF* mtx, f32 x, f32 y, f32 z) {
    Vec3f v;

    v.x = x;
    v.y = y;
    v.z = z;
    FUN_0020bba4(mtx, mtx, &v);
}

s32 FUN_003b8a70(PlayState* play, s32 limbIndex, MtxF* mtx, Unk3B8A70* self) {
    if (limbIndex == 0) {
        Mtx_Translate(mtx, 0.0f, 0.0f, self->unk_28E);
    }
    return 0;
}

s32 FUN_00375510(PlayState* play, s32 limbIndex, MtxF* mtx, Unk375510* self) {
    if ((!self->unk_76A || play->actorCtx.lensMaskSize == 100) && limbIndex == 0) {
        Mtx_Translate(mtx, 0.0f, 2300.0f, 0.0f);
    }
    return 0;
}

s32 FUN_00327314(PlayState* play, s32 limbIndex, MtxF* mtx, Unk327314* self) {
    if (self->unk_E58 != 13 && limbIndex == 28) {
        Mtx_Translate(mtx, self->unk_EC4.x, self->unk_EC4.y, self->unk_EC4.z);
    }
    return 0;
}
}
