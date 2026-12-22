/* armcc 5.04 b82 matched TU. */
/* FUN_0031193c (0x31193C), mm's func_809A54B4. From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Armos/z_obj_armos.c. As mm's but for
 * `this`, which is `self` in C++ as in zeldaret/oot3d, and unk_266, cleared with memset (armcc's
 * __ARM_common_memclr4_8). */
#include "game/actors/Obj_Armos/z_obj_armos.h"
#include <string.h>

extern "C" {

void FUN_0031193c(ObjArmos* self) {
    self->updBgCheckInfoFlags = UPDBGCHECKINFO_FLAG_4;
    self->actionFunc = func_809A54E0;
    memset(self->unk_266, 0, sizeof(self->unk_266));
}
}
