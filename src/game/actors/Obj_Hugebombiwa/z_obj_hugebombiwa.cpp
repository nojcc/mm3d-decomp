/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Hugebombiwa/z_obj_hugebombiwa.c.
 * FUN_004dc0b8 (0x4DC0B8) is mm's ObjHugebombiwa_Update; actionFunc is at +0x3E0 (mm: +0x4B4). */
#include "game/actors/Obj_Hugebombiwa/z_obj_hugebombiwa.h"

extern "C" {

void FUN_004dc0b8(Actor* thisx, PlayState* play) {
    ObjHugebombiwa* self = (ObjHugebombiwa*)thisx;

    self->actionFunc(self, play);
}
}
