/* armcc 5.04 b82. NON_MATCHING: see func_80BA215C. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Elf_Msg6/z_elf_msg6.c.
 * func_80BA215C, in its own unit so the static in z_elf_msg6.cpp stays inlined.
 * `this` is `self`.
 * MM3D's: there is no distance check. The fairy setup is inlined, the text id is negated, and
 * CutsceneManager_Queue takes the extra argument 0. */
#include "game/actors/Elf_Msg6/z_elf_msg6.h"
#include "game/actors/En_Elf/z_en_elf.h"

extern "C" {

#ifdef NON_MATCHING
// 20 off, one short. The text id is negated after the null check, where the game negates it first, and
// there is no sign-extend of it.
void func_80BA215C(ElfMsg6* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        Actor_Kill(&self->actor);
        return;
    }

    Player* player = GET_PLAYER(play);
    EnElf* tatl = (EnElf*)player->tatlActor;
    if (tatl != NULL) {
        player->tatlTextId = -self->actor.textId;
        CutsceneManager_Queue(CS_ID_GLOBAL_TALK, 0);
        tatl->elfMsg = &self->actor;
        if (self->actor.csId == CS_ID_NONE) {
            self->actor.csId = CS_ID_GLOBAL_TALK;
        }
    }
}
#endif
}
