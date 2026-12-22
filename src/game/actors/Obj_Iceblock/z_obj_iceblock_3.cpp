/* armcc 5.04 b82 matched TU. */
/* FUN_004180cc (0x4180CC) and FUN_004467c0 (0x4467C0): out-of-line copies of mm's func_80A25CF4 and func_80A25FA0.
 * From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Iceblock/z_obj_iceblock.c. As mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and the inlined func_80A25404, which clears unk_26E with memset (armcc's __ARM_common_memclr4_8)
 * as in z_obj_iceblock_2.cpp. Both shapes occur twice in the game, so they keep FUN_ names. */
#include "game/actors/Obj_Iceblock/z_obj_iceblock.h"
#include <string.h>

extern "C" {

void FUN_004180cc(ObjIceblock* self) {
    memset(self->unk_26E, 0, sizeof(self->unk_26E));
    self->actionFunc = func_80A25D28;
}

void FUN_004467c0(ObjIceblock* self) {
    memset(self->unk_26E, 0, sizeof(self->unk_26E));
    self->actionFunc = func_80A25FD4;
}
}
