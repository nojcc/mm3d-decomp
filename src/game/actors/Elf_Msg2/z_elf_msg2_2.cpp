/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Elf_Msg2/z_elf_msg2.c.
 * func_8096EFD0, in its own unit so the statics inlined into z_elf_msg2.cpp stay there.
 * `this` is `self`. The setup and the text id are inlined. */
#include "game/actors/Elf_Msg2/z_elf_msg2.h"

extern "C" {

static void ElfMsg2_SetupAction(ElfMsg2* self, ElfMsg2ActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

static s32 func_8096EE50(ElfMsg2* self) {
    return ELFMSG2_GET_FF(&self->actor) + 0x200;
}

void func_8096EFD0(ElfMsg2* self, PlayState* play) {
    if ((self->actor.home.rot.y < 0) && (self->actor.home.rot.y >= -0x80) &&
        Flags_GetSwitch(play, -self->actor.home.rot.y - 1)) {
        ElfMsg2_SetupAction(self, func_8096EF98);
        self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_TALK_WITH_C_UP);
        self->actor.textId = func_8096EE50(self);
    }
}
}
