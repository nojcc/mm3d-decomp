/* armcc 5.04 b82 matched TU. */
/* EnSth_MoonLookingIdle (0x57C4F8): looks at the moon and offers to talk about it to a player in front of it. Written
 * from the game's code. */
#include "game/actors/En_Sth/z_en_sth.h"

static inline s32 IsWithin(s16 diff, f32 limit) {
    s16 a = ABS(diff);
    return a < limit;
}

extern "C" {

void EnSth_MoonLookingIdle(EnSth* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = FUN_00310554;
    } else if ((self->actor.xzDistToPlayer < 100.0f) || self->actor.isLockedOn) {
        if ((gCommonData.save.time >= 0x4000) && (gCommonData.save.time <= 0xC000)) {
            self->actor.textId = 0x1130;
        } else {
            self->actor.textId = 0x1131;
        }
        if (IsWithin(self->actor.yawTowardsPlayer - GET_PLAYER(play)->actor.shape.rot.y - 0x8000, 16384.0f)) {
            Actor_OfferTalk(&self->actor, play, 110.0f);
        }
    }
}

#ifdef NON_MATCHING
// The PostLimbDraw: keeps the head's place in the focus. 8 words off: the registers
// that keep the arguments, and the static's addresses, which only the build knows.
void FUN_002bd3c0(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    static Vec3fCtor sFocusOffset(700.0f, 400.0f, 0.0f);
    EnSth* self = (EnSth*)thisx;

    if (STH_GET_SWAMP_BODY(&self->actor) ? (limbIndex == AHG_LIMB_HEAD) : (limbIndex == STH_LIMB_HEAD)) {
        FUN_00224540(&self->actor.focus.pos, mtx, &sFocusOffset);
    }
}
#endif
}
