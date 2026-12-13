/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Time_Tag/z_en_time_tag.c.
 * EnTimeTag_Diary_AfterOcarina, in its own unit.
 * `this` is `self`.
 * MM3D's: Evan's second snippet also queues notebook events 0xD4 and 0xD5 with the text id. */
#include "game/actors/En_Time_Tag/z_en_time_tag.h"

extern "C" {

void EnTimeTag_Diary_AfterOcarina(EnTimeTag* self, PlayState* play) {
    if (TIMETAG_DIARY_TIMER(&self->actor) > 0) {
        TIMETAG_DIARY_TIMER(&self->actor)--;
        return;
    }

    if (TIMETAG_DIARY_SONG(&self->actor) != TIMETAG_DIARY_SONG_EVAN_PART1) {
        Message_ContinueTextbox(play, 0x1230);
        Message_BombersNotebookQueueEvent(play, 0xD4, 0x1230);
        Message_BombersNotebookQueueEvent(play, 0xD5, 0x1230);
    } else {
        Message_ContinueTextbox(play, 0x122D);
    }
    self->actionFunc = EnTimeTag_Diary_Cutscene;
}
}
