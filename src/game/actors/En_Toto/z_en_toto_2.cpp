/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Toto/z_en_toto.c.
 * EnToto_SetupTalk in its own unit so it does not reschedule the matched functions in z_en_toto.cpp.
 * The wave is FUN_00515538 with the animation index. animIndex is stored as 0, mm's ENTOTO_ANIM_TALK_SITTING
 * enum; the header macro of that name is the sitting animation index. The standing morph takes index 8. */
#include "game/actors/En_Toto/z_en_toto.h"

extern "C" {

void EnToto_SetupTalk(EnToto* self, PlayState* play) {
    if (play->sceneNum == SCENE_SONCHONOIE) {
        FUN_00515538(&self->skelAnime, ENTOTO_ANIM_WAVE_HELLO, -4.0f);
        self->animIndex = 0;
    } else {
        if (self->speakData->talkActionIndex == ENTOTO_TALK_NEXT_MESSAGE) {
            Message_BombersNotebookQueueEvent(play, BOMBERS_NOTEBOOK_EVENT_MET_TOTO, -1);
        }
        Animation_MorphToLoop(&self->skelAnime, ENTOTO_ANIM_TALK_STANDING, -4.0f);
    }
}
}
