/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mnk/z_en_mnk.c.
 * EnMnk_Monkey_FollowPathAndWait, with EnMnk_Monkey_SetAnim and EnMnk_PlayWalkSfx inlined. */
#include "game/actors/En_Mnk/z_en_mnk.h"

extern "C" {

#ifdef NON_MATCHING
void EnMnk_Monkey_FollowPathAndWait(EnMnk* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    if (FUN_002c09e8(self, 2) != 0) {
        self->pathIndex = self->path->additionalPathIndex;
        if (self->pathIndex == ADDITIONAL_PATH_INDEX_NONE) {
            Flags_SetSwitch(play, MONKEY_GET_SWITCH_FLAG(&self->actor));
            Actor_Kill(&self->actor);
            return;
        }
        EnMnk_Monkey_SetAnim(self, 0);
        self->actionFunc = EnMnk_Monkey_WaitToFollowPath;
        self->actor.speed = 0.0f;
    }
    EnMnk_PlayWalkSfx(self);
}
#endif
}
