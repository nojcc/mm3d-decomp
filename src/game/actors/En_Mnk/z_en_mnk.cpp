/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Mnk/z_en_mnk.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * - mm's PictoActor is the actor (self->actor for mm's this->picto.actor);
 * - EnMnk_Monkey_SetAnim is static, as the game inlines it, and defined after its caller: defined before it,
 *   armcc sets up EnMnk_Monkey_ChangeAnim's arguments in another order.
 */
#include "game/actors/En_Mnk/z_en_mnk.h"

extern "C" {

static void EnMnk_Monkey_SetAnim(EnMnk* self, s32 animIndex);

void EnMnk_Monkey_WaitToTalkAfterSaved(EnMnk* self, PlayState* play) {
    self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;
    SkelAnime_Update(&self->skelAnime);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = EnMnk_Monkey_TalkAfterSaved;
        EnMnk_Monkey_SetAnim(self, 7);
    } else if ((self->actor.xzDistToPlayer < 100.0f) && Player_IsFacingActor(&self->actor, 0x3000, play)) {
        Actor_OfferTalk(&self->actor, play, 110.0f);
    }
}

static void EnMnk_Monkey_SetAnim(EnMnk* self, s32 animIndex) {
    EnMnk_Monkey_ChangeAnim(self, animIndex, ANIMMODE_LOOP, -5.0f);
}
}
