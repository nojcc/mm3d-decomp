/* armcc 5.04 b82. NON_MATCHING: see EnAn_Talk. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_An/z_en_an.c.
 * EnAn_Talk: MM3D's timer is 30 (0x51AD30), mm's 20, and the first time the script at 0x66F972 ends it also sets
 * play->unk_C4F4 and a bit of the save (0x51AD38 to 0x51AD68). */
#include "game/actors/En_An/z_en_an.h"

extern "C" {

#ifdef NON_MATCHING
// 4 words off, same size: the game has the two positions 4 bytes higher on the stack (0x51ADB4).
void EnAn_Talk(EnAn* self, PlayState* play) {
    if (MsgEvent_RunScript(&self->actor, play, self->msgScript, self->msgScriptCallback, &self->msgScriptPos)) {
        SubS_SetOfferMode(&self->stateFlags, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);

        self->stateFlags &= ~0x20;
        self->stateFlags |= 0x200;
        self->loseAttentionTimer = 30;
        self->msgScriptPos = 0;

        if (!(gCommonData.save.unk_12D1 & 0x40) && (self->msgScript == D_0066F972)) {
            play->unk_C4F4 = 0x285;
            gCommonData.save.unk_12D1 |= 0x40;
        }
        self->actionFunc = FUN_00348c10;
        return;
    }

    if ((self->scheduleResult == 1) || (self->scheduleResult == 3) || (self->scheduleResult == 12) ||
        (self->scheduleResult == 14) || (self->scheduleResult == 25)) {
        return;
    }

    if ((self->lookAtActor != NULL) && (self->lookAtActor->update != NULL)) {
        s16 yaw;
        Vec3f lookAtPos;
        Vec3f pos;

        Math_Vec3f_Copy(&lookAtPos, &self->lookAtActor->world.pos);
        Math_Vec3f_Copy(&pos, &self->actor.world.pos);
        yaw = Math_Vec3f_Yaw(&pos, &lookAtPos);

        Math_ApproachS(&self->actor.shape.rot.y, yaw, 4, 0x2AA8);
    }
}
#endif
}
