/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Part/z_en_part.c.
 * func_80865390 as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. MM3D's takes one of the actor's
 * pieces as a third argument, and what mm keeps in the actor is in the piece (0x4A28C0); the random part of unk146 is
 * 3/2 of mm's, rounded (0x4A2930 to 0x4A297C), and 150 stands where mm has 100 (0x4A28FC). */
#include "game/actors/En_Part/z_en_part.h"

extern "C" {

void func_80865390(EnPart* self, PlayState* play, EnPartPiece* piece) {
    piece->actionFuncIndex = 1;
    piece->rotY = Rand_ZeroOne() * 20000.0f;
    switch (piece->params) {
        case ENPART_TYPE_1:
        case ENPART_TYPE_4:
            piece->unk146 += (s32)((TRUNCF_BINANG(Rand_ZeroOne() * 17.0f) + 5) * 3.0f / 2.0f + 0.5f);
            piece->velocityY = Rand_ZeroOne() * 5.0f + 4.0f;
            piece->gravity = -0.6f - (Rand_ZeroOne() * 0.5f);
            piece->unk14C = 0.15f;
            break;

        case ENPART_TYPE_15:
            piece->rotY = self->actor.parent->shape.rot.y + 0x8000;
            piece->unk146 = 150;
            piece->velocityY = 7.0f;
            piece->speed = 2.0f;
            piece->gravity = -1.0f;
            break;

        default:
            break;
    }
}
}
