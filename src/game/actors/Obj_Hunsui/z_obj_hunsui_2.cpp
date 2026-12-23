/* armcc 5.04 b82 matched TU. */
/* FUN_004c41e4 (0x4C41E4): swaps bit 2 of the halfword at +0x222 for bit 0x10 and sets the function at +0x20C. Written
 * from the game's code. */
#include "game/actors/Obj_Hunsui/z_obj_hunsui.h"

extern "C" {

void FUN_004c41e4(ObjHunsui* self) {
    self->unk_172 &= ~2;
    self->unk_174 = 240.0f;
    self->unk_172 |= 0x10;
    self->actionFunc = func_80B9D508;
}
}
