/* armcc 5.04 b82 matched TU. */
/* func_80A292A8 (0x43C44C): draws its ten pieces. Written from the game's code. */
#include "global.h"
#include "game/actors/En_Bigpamet/z_en_bigpamet.h"

static inline void Scale(MtxF* mtx, f32 x, f32 y, f32 z) {
    mtx->mf[0][0] *= x;
    mtx->mf[1][0] *= x;
    mtx->mf[2][0] *= x;
    mtx->mf[0][1] *= y;
    mtx->mf[1][1] *= y;
    mtx->mf[2][1] *= y;
    mtx->mf[0][2] *= z;
    mtx->mf[1][2] *= z;
    mtx->mf[2][2] *= z;
}

extern "C" {

void func_80A292A8(EnBigpamet* self, PlayState* play) {
    if (self->unk_2A2 > 0) {
        Mtx34 mtx(self->actor.modelMtx);
        EnBigpametUnkStruct* piece = self->unk_D38;
        s32 i;

        for (i = 0; i < 10; i++, piece++) {
            FUN_001f0738(&mtx, piece->unk_00, &piece->unk_18);
            Scale(&mtx, piece->unk_20, piece->unk_20, piece->unk_20);
            if (self->unk_8C0[i] != NULL) {
                FUN_001fe898(self->unk_8C0[i], &mtx);
                FUN_0020a898(self->unk_8C0[i], 0);
            }
        }
    }
}
}
