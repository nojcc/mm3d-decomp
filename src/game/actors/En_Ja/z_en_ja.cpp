/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ja/z_en_ja.c.
 * func_80BC22F4, with EnJa_GetMsgScript inlined. `this` is `self`. MM3D's: with the troupe leader's mask and bit 0x20
 * of unk_12CC the scripts are others (0x51D10C to 0x51D168), both jugglers change their animations with bit 0x40 of
 * unk_340 (0x51D194 to 0x51D248), and bit 8 is cleared for the actor, for its child and for the actor again (0x51D1CC
 * to 0x51D1F8). */
#include "game/actors/En_Ja/z_en_ja.h"

extern "C" {

static MsgScript* EnJa_GetMsgScript(EnJa* self, PlayState* play) {
    switch (self->scheduleResult) {
        case 1:
            if (ENJA_GET_3(&self->actor) == 0) {
                return D_0067AA07;
            }
            return D_0067AA45;

        case 2:
            if (ENJA_GET_3(&self->actor) == 0) {
                if ((gCommonData.save.unk_12CC & 0x20) && (Player_GetMask(play) == PLAYER_MASK_CIRCUS_LEADER)) {
                    return D_0067AA83;
                }
                return D_0067AA26;
            }
            if ((gCommonData.save.unk_12CC & 0x20) && (Player_GetMask(play) == PLAYER_MASK_CIRCUS_LEADER)) {
                return D_0067AA99;
            }
            return D_0067AA64;

        default:
            return D_0067AA07;
    }
}

void func_80BC22F4(EnJa* self, PlayState* play) {
    if (MsgEvent_RunScript(&self->actor, play, EnJa_GetMsgScript(self, play), self->msgScriptCallback,
                           &self->msgScriptPos)) {
        EnJa* child = (EnJa*)self->actor.child;

        if (self->unk_340 & 0x40) {
            if (ENJA_GET_3(&self->actor) == 0) {
                FUN_0029a244(self, 4);
                FUN_0029a244(child, 5);
            } else {
                FUN_0029a244(self, 5);
                FUN_0029a244(child, 4);
            }
        }
        self->unk_340 &= ~8;
        child->unk_340 &= ~8;
        self->unk_340 &= ~8;
        SubS_SetOfferMode(&self->unk_340, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
        self->msgScriptPos = 0;
        self->unk_340 |= 0x10;
        self->actor.shape.rot.y = self->actor.world.rot.y;
        self->actionFunc = FUN_0036da58;
    }
}
}
