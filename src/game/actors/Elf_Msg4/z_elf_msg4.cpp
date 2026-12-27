/* armcc 5.04 b82. NON_MATCHING: see ElfMsg4_Update. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Elf_Msg4/z_elf_msg4.c. Function bodies as mm's but for `this`, which is `self`. The actor is
 * the one of the profile at 0x66E814 (id 0x168); its update kills it once the actor at +0x1F8 has no update (0x3F3FF4),
 * which among mm's Elf_Msg actors only Elf_Msg4 does. func_80AFD380 is static: MM3D inlines it. */
#include "game/actors/Elf_Msg4/z_elf_msg4.h"

extern "C" {

#ifdef NON_MATCHING
static s32 func_80AFD380(ElfMsg4* self, PlayState* play) {
    if ((self->actor.home.rot.y > 0) && (self->actor.home.rot.y <= 0x80) &&
        Flags_GetSwitch(play, self->actor.home.rot.y - 1)) {
        if (ELFMSG4_GET_SWITCH_FLAG(&self->actor) != 0x7F) {
            Flags_SetSwitch(play, ELFMSG4_GET_SWITCH_FLAG(&self->actor));
        }
        Actor_Kill(&self->actor);
        return true;
    }
    if (self->actor.home.rot.y == 0x81) {
        if (Flags_GetClear(play, self->actor.room)) {
            if (ELFMSG4_GET_SWITCH_FLAG(&self->actor) != 0x7F) {
                Flags_SetSwitch(play, ELFMSG4_GET_SWITCH_FLAG(&self->actor));
            }
            Actor_Kill(&self->actor);
            return true;
        }
    }
    if (ELFMSG4_GET_SWITCH_FLAG(&self->actor) == 0x7F) {
        return false;
    }
    if (Flags_GetSwitch(play, ELFMSG4_GET_SWITCH_FLAG(&self->actor))) {
        Actor_Kill(&self->actor);
        return true;
    }
    return false;
}

// 3 words off, one long. The game tests home.rot.y against both limits with one adds and bcc (0x3F402C), armcc keeps
// the add, the compare and bcs.
void ElfMsg4_Update(Actor* thisx, PlayState* play) {
    Actor* bgActor;
    ElfMsg4* self = (ElfMsg4*)thisx;

    if (!func_80AFD380(self, play)) {
        bgActor = self->elfMsg5;
        if ((bgActor != NULL) && (bgActor->update == NULL)) {
            Actor_Kill(&self->actor);
            return;
        }

        if ((bgActor != NULL) && Actor_TalkOfferAccepted(bgActor, &play->state)) {
            if (ELFMSG4_GET_SWITCH_FLAG(thisx) != 0x7F) {
                Flags_SetSwitch(play, ELFMSG4_GET_SWITCH_FLAG(thisx));
            }
            Actor_Kill(&self->actor);
            return;
        }

        if ((self->actor.home.rot.y >= 0) || (self->actor.home.rot.y < -0x80) ||
            Flags_GetSwitch(play, -1 - self->actor.home.rot.y)) {
            self->actionFunc(self, play);
        }
    }
}
#endif
}
