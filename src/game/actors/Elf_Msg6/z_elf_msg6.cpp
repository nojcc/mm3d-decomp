/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Elf_Msg6/z_elf_msg6.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_80BA1C00 is
 * static (MM3D inlines it), and CutsceneManager_IsNext and CutsceneManager_Queue take a second argument (0 and 1). */
#include "game/actors/Elf_Msg6/z_elf_msg6.h"

extern "C" {

#ifdef NON_MATCHING
// 20 words off.
static bool func_80BA1C00(ElfMsg6* self) {
    return (self->actor.xzDistToPlayer < (100.0f * self->actor.scale.x)) &&
           ((self->actor.playerHeightRel >= 0.0f) && (self->actor.playerHeightRel < (100.0f * self->actor.scale.y)));
}

void func_80BA1F80(ElfMsg6* self, PlayState* play) {
    if ((ELFMSG6_GET_F0(&self->actor) == 1) && CHECK_WEEKEVENTREG(WEEKEVENTREG_83_02)) {
        Actor_Kill(&self->actor);
        return;
    }

    if (func_80BA1C00(self)) {
        if (CutsceneManager_IsNext(self->actor.csId, 0)) {
            CutsceneManager_StartWithPlayerCs(self->actor.csId, NULL);
            Flags_SetSwitch(play, ELFMSG6_SWITCH_FLAG(&self->actor));
            Actor_Kill(&self->actor);
            return;
        }

        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
#endif
}
