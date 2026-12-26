/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Poh/z_en_poh.c: func_80B2CB60, which
 * z_en_poh.cpp calls out of line, where armcc would inline it in one unit. Body as mm's but for `this`, which is
 * `self` in C++ as in zeldaret/oot3d, and MM3D's: the animation is an index (FUN_00512ba4, mm's Animation_PlayLoop),
 * the play speed is set back to 1 and skelAnime.unk_89 cleared, and Rand_S16Offset is the frame-scaled FUN_001f7488. */
#include "game/actors/En_Poh/z_en_poh.h"

extern "C" {

#ifdef NON_MATCHING
// Near miss, 2 off: the zero for the byte at 0x281 is made in r0 here and in r1 in the game.
void func_80B2CB60(EnPoh* self) {
    FUN_00512ba4(&self->skelAnime, 2);
    self->skelAnime.unk_3C.playSpeed = 1.0f;
    self->skelAnime.unk_89 = 0;
    self->unk_18E = FUN_001f7488(15, 3);
    self->colliderCylinder.base.acFlags |= AC_ON;
    self->actionFunc = func_80B2CBBC;
}
#endif
}
