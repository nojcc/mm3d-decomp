/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Elf_Msg5/z_elf_msg5.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the parameter, which is
 * declared as the ElfMsg5 it is rather than cast from Actor. */
#include "game/actors/Elf_Msg5/z_elf_msg5.h"

extern "C" {

void ElfMsg5_Update(ElfMsg5* self, PlayState* play) {
    if ((self->actor.home.rot.y >= 0) || (self->actor.home.rot.y < -0x80) ||
        Flags_GetSwitch(play, -self->actor.home.rot.y - 1)) {
        self->actionFunc(self, play);
    }
}
}
