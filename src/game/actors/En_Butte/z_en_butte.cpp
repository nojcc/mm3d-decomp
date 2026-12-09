/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Butte/z_en_butte.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D's: func_8091C0A0 (static: MM3D inlines it) draws unk_24C with
 * FUN_001f7488, the frame-scaled Rand_S16Offset. D_8091D324 is reached by its address (symbols/data.csv), as
 * func_8091C748 loads it from its own literal; the file's data block (0x672014-0x672114) is not placed yet: its first
 * object (0x672044, mm's D_8091D39C) is read only by the draw's flash.
 */
#include "game/actors/En_Butte/z_en_butte.h"

extern "C" {

static void func_8091C0A0(EnButte* self, EnButteStruct* arg1) {
    if (self->unk_24E == 0) {
        if (Rand_ZeroOne() < 0.6f) {
            self->unk_24E = 1;
        } else {
            self->unk_24E = 2;
        }
    } else {
        self->unk_24E = 0;
    }
    self->unk_24C = FUN_001f7488(arg1->unk_00, arg1->unk_02);
}

void func_8091C748(EnButte* self) {
    func_8091C0A0(self, &D_8091D324[self->unk_24E]);
    self->actionFunc = func_8091C794;
}
}
