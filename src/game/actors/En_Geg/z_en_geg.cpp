/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Geg/z_en_geg.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's talk distance:
 * func_80BB30B4 offers to talk within 180 units where mm's limit is 150. func_80BB3318 steps the speed toward mm's
 * 10 times 2/3 (30 frames a second); its static waypoints are the unplaced D_80BB4044 in the unit's data. */
#include "game/actors/En_Geg/z_en_geg.h"

extern "C" {

void func_80BB30B4(EnGeg* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (player->transformation == PLAYER_FORM_GORON) {
            self->unk_496 = 0xD6A;
        } else if (Player_GetMask(play) == PLAYER_MASK_DON_GERO) {
            self->unk_496 = 0xD89;
        } else {
            self->unk_496 = 0xD6E;
        }
        Message_StartTextbox(play, self->unk_496, &self->actor);
        self->actionFunc = func_80BB27D4;
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
    } else if (self->actor.xzDistToPlayer < 180.0f) {
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        Actor_OfferTalk(&self->actor, play, 180.0f);
    }
}

void func_80BB3318(EnGeg* self, PlayState* play) {
    s16 sp46;
    f32 sp40;

    if (self->unk_4D8 < 2) {
        sp46 = Math_Vec3f_Yaw(&self->actor.world.pos, &D_80BB4044[self->unk_4D8]);
        sp40 = Math_Vec3f_DistXZ(&self->actor.world.pos, &D_80BB4044[self->unk_4D8]);
        Math_SmoothStepToS(&self->actor.world.rot.y, sp46, 4, 0x3E8, 1);
        if (sp40 < 20.0f) {
            self->unk_4D8++;
        }
        self->actor.shape.rot.y = self->actor.world.rot.y;
        func_800AE930(&play->colCtx, (EffectTireMark*)Effect_GetByIndex(self->unk_4DC), &self->actor.world.pos, 18.0f,
                      self->actor.shape.rot.y, self->actor.floorPoly, self->actor.floorBgId);
    }

    if (CutsceneManager_GetCurrentCsId() != self->csIdList[7]) {
        func_800AEF44((EffectTireMark*)Effect_GetByIndex(self->unk_4DC));
        Actor_Kill(&self->actor);
    } else {
        Math_ApproachF(&self->actor.speed, 10.0f * 2.0f / 3.0f, 0.2f, 1.0f);
        Actor_MoveWithGravity(&self->actor);
    }

    Actor_PlaySfx_Flagged(&self->actor, NA_SE_EN_GOLON_SIRLOIN_ROLL);
}

#ifdef NON_MATCHING
// 3 words off: the game repeats `strb` and `pop` for the true case where armcc branches to one store. MM3D's: the
// skeleton's archive is picked by unk_D18 for mm's gSegments[6], and it sets skelAnime.unk_89 after the change.
void EnGeg_ChangeAnim(EnGeg* self, PlayState* play) {
    if (self->unk_D18 == self->unk_A40) {
        self->skelAnime.zarInfo = self->unk_A44;
    } else {
        self->skelAnime.zarInfo = self->unk_A48;
    }
    SubS_ChangeAnimationByInfoS(&self->skelAnime, sEnGegAnimationInfo, self->animIndex);
    if (((self->unk_D18 == self->unk_A40) && (self->skelAnime.unk_3C.animation == (struct AnimationHeader*)9)) ||
        ((self->unk_D18 != self->unk_A40) && ((self->skelAnime.unk_3C.animation == (struct AnimationHeader*)5) ||
                                              (self->skelAnime.unk_3C.animation == (struct AnimationHeader*)6)))) {
        self->skelAnime.unk_89 = true;
    } else {
        self->skelAnime.unk_89 = false;
    }
}
#endif
}
