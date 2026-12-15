/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ah/z_en_ah.c.
 * MM3D's: EnAh_GetMsgScript is static, so it is inlined; the day is gCommonData.save.day; unk_2F4 is 30
 * (mm's 20, scaled by 3 / 2). FUN_0028f87c (mm's EnAh_ChangeAnim) passes the skeleton plus 4 to
 * SubS_ChangeAnimationByInfoS. The shape is shared, so the symbol is FUN_.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/En_Ah/z_en_ah.h"

extern "C" {

static MsgScript* EnAh_GetMsgScript(EnAh* self, PlayState* play) {
    if (Player_GetMask(play) == PLAYER_MASK_KAFEIS_MASK) {
        return D_80BD3E08;
    }

    switch (self->scheduleResult) {
        case 1:
            if (gCommonData.save.day == 2) {
                return D_80BD3DF0;
            }
            return D_80BD3DE8;

        case 2:
            return D_80BD3DF8;

        default:
            break;
    }
    return NULL;
}

void func_80BD3768(EnAh* self, PlayState* play) {
    Vec3f sp40;
    Vec3f sp34;

    if (MsgEvent_RunScript(&self->actor, play, EnAh_GetMsgScript(self, play), NULL, &self->msgScriptPos)) {
        SubS_SetOfferMode(&self->unk_2D8, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
        self->unk_2D8 &= ~8;
        self->unk_2D8 |= 0x80;
        self->unk_2F4 = 30;
        self->msgScriptPos = 0;
        self->actionFunc = func_80BD36B8;
    } else if (self->scheduleResult != 2) {
        if (self->unk_1E4 != NULL) {
            Math_Vec3f_Copy(&sp40, &self->unk_1E4->world.pos);
            Math_Vec3f_Copy(&sp34, &self->actor.world.pos);
            Math_ApproachS(&self->actor.shape.rot.y, Math_Vec3f_Yaw(&sp34, &sp40), 4, 0x2AA8);
        }
    }
}

s32 FUN_0028f87c(EnAh* self, s32 animIndex) {
    s32 changeAnim = false;
    s32 didAnimChange = false;

    if ((animIndex == 0) || (animIndex == 1)) {
        if ((self->animIndex != 0) && (self->animIndex != 1)) {
            changeAnim = true;
        }
    } else if (self->animIndex != animIndex) {
        changeAnim = true;
    }

    if (changeAnim) {
        self->animIndex = animIndex;
        didAnimChange =
            SubS_ChangeAnimationByInfoS((SkelAnime*)((char*)&self->skelAnime + 4), sEnAhAnimationInfo, animIndex);
        CopyF32(&self->animPlaySpeed, &self->skelAnime.startFrame);
    }

    return didAnimChange;
}
}
