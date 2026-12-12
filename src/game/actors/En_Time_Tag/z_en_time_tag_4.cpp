/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Time_Tag/z_en_time_tag.c.
 * EnTimeTag_Diary_Wait in its own unit: defining it in z_en_time_tag.cpp reschedules the functions already matched
 * there. mm's body, without the fake `if (1) {}`. */
#include "game/actors/En_Elf/z_en_elf.h"
#include "game/actors/En_Time_Tag/z_en_time_tag.h"

extern "C" {

#ifdef NON_MATCHING
// 4 words off, same size. The branches, the two nops, and the pool match. The timer value is in r0 and the action
// pointer is loaded after the halfword store; the game keeps the timer in r1 and loads the pointer first.
void EnTimeTag_Diary_Wait(EnTimeTag* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (GET_PLAYER_FORM == PLAYER_FORM_ZORA) {
            if (TIMETAG_DIARY_GET_TYPE(&self->actor) == TIMETAG_DIARY_LULU) {
                Message_StartTextbox(play, 0x101C, &self->actor);
            } else {
                Message_StartTextbox(play, 0x122B, &self->actor);
            }
            TIMETAG_DIARY_TIMER(&self->actor) = 1;
        } else {
            Message_StartTextbox(play, 0x122A, &self->actor);

            ((EnElf*)GET_PLAYER(play)->tatlActor)->unk_264 |= 4;
            Actor_ChangeFocus(&self->actor, play, GET_PLAYER(play)->tatlActor);
            TIMETAG_DIARY_TIMER(&self->actor) = 0;
        }
        self->actionFunc = EnTimeTag_Diary_Cutscene;
    } else if ((self->actor.xzDistToPlayer < 100.0f) && Player_IsFacingActor(&self->actor, 0x3000, play)) {
        Actor_OfferTalk(&self->actor, play, 110.0f);
    }
}
#endif
}
