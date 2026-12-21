/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bombers2/z_en_bombers2.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's
 * EnBombers2_AwaitTalk: it offers talk while yawDiffAbs <= 0x3BB4 (mm's < 0x3BB5, the same range).
 * EnBombers2_SetupTalking is static (MM3D inlines it). sTextIds is game data (sEnBombers2TextIds).
 * EnBombers2_Init (NON_MATCHING) builds the skeleton from the object's archive (Actor_GetObjectZARInfo,
 * ZARInfo_GetCMBByIndex and FUN_004c3b88 with animation 18), sets up the face animations, and adds the cosine to
 * world.pos.z directly before setting hasMovedAside (mm keeps it in a local and sets the flag first). */
#include "game/actors/En_Bombers2/z_en_bombers2.h"

#define ENTR_SCENE_EAST_CLOCK_TOWN 0x69
#define ENBOMBERS2_SKEL_ANIM_IDLE 18 // gBomberIdleAnim's index in the object

extern "C" {

void EnBombers2_SetupAwaitTalk(EnBombers2* self) {
    if (!self->hasMovedAside) {
        EnBombers2_ChangeAnim(self, ENBOMBERS2_ANIM_TAUNT, 1.0f);
    } else {
        EnBombers2_ChangeAnim(self, ENBOMBERS2_ANIM_IDLE, 1.0f);
    }
    self->action = ENBOMBERS2_ACTION_WAITING;
    self->actionFunc = EnBombers2_AwaitTalk;
}

static void EnBombers2_SetupTalking(EnBombers2* self) {
    if ((self->textIdIndex == 0) || (self->textIdIndex == 1)) {
        EnBombers2_ChangeAnim(self, ENBOMBERS2_ANIM_ARM_SWIPE, 1.0f);
    } else {
        EnBombers2_ChangeAnim(self, ENBOMBERS2_ANIM_TALK_HANDS_ON_HIPS, 1.0f);
    }

    self->animPhase = 0;
    if (self->hasMovedAside) {
        EnBombers2_ChangeAnim(self, ENBOMBERS2_ANIM_SALUTE, 1.0f);
    }
    self->action = ENBOMBERS2_ACTION_TALKING;
    self->actionFunc = EnBombers2_Talking;
}

void EnBombers2_AwaitTalk(EnBombers2* self, PlayState* play) {
    s32 yawDiffAbs;
    s16 yawDiff;
    Player* player;

    yawDiff = self->actor.yawTowardsPlayer - self->actor.world.rot.y;
    yawDiffAbs = ABS_ALT(yawDiff);
    player = GET_PLAYER(play);

    switch (player->transformation) {
        case PLAYER_FORM_GORON:
        case PLAYER_FORM_ZORA:
            self->textIdIndex = 1;
            self->talkState = TEXT_STATE_EVENT;
            break;

        case PLAYER_FORM_DEKU:
        case PLAYER_FORM_HUMAN:
            self->textIdIndex = 2;
            self->talkState = TEXT_STATE_EVENT;
            break;

        default:
            break;
    }
    if (self->hasMovedAside) {
        self->textIdIndex = 7;
    }
    self->actor.textId = sEnBombers2TextIds[self->textIdIndex];

    if (Text_GetFaceReaction(play, FACE_REACTION_SET_BOMBERS_HIDEOUT_GUARD) != 0) {
        self->actor.textId = Text_GetFaceReaction(play, FACE_REACTION_SET_BOMBERS_HIDEOUT_GUARD);
    }

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->bodyRotTargetAngle = self->actor.world.rot.y;
        SET_WEEKEVENTREG(WEEKEVENTREG_TALKED_TO_BOMBERS_GUARD);
        EnBombers2_SetupTalking(self);
        return;
    }
    if (yawDiffAbs <= 0x3BB4) {
        Actor_OfferTalk(&self->actor, play, 70.0f);
    }
}

#ifdef NON_MATCHING
// 13 words off, register allocation only: the game copies thisx to r4 before the mass store (armcc stores through
// r0 first), and holds the face animations' -1 in r1 and the flags byte in r0 and r2 where armcc swaps them.
void EnBombers2_Init(Actor* thisx, PlayState* play) {
    EnBombers2* self = (EnBombers2*)thisx;

    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 19.0f);
    self->zarInfo = Actor_GetObjectZARInfo(&self->actor, play);
    FUN_004c3b88(self->zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(self->zarInfo, 0, 1), self->actor.unk_17C,
                 (struct AnimationHeader*)ENBOMBERS2_SKEL_ANIM_IDLE, self->jointTable, self->morphTable,
                 OBJECT_CS_LIMB_MAX);
    self->actor.unk_020[0] |= 8;
    SkelAnime_SetFaceAnimations(self->unk_970, &self->skelAnime, 0, 1, -1);
    self->actor.attentionRangeType = ATTENTION_RANGE_6;
    Collider_InitAndSetCylinder(play, &self->collider, &self->actor, &sEnBombers2CylinderInit);

    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_ENTERED_BOMBERS_CODE) ||
        (gCommonData.entrance == ENTRANCE(EAST_CLOCK_TOWN, 2))) {
        self->actor.world.pos.x += Math_SinS(self->actor.home.rot.y + 0xC100) * 50.0f;
        self->actor.world.pos.z += Math_CosS(self->actor.home.rot.y + 0xC100) * 50.0f;
        self->hasMovedAside = true;
    }
    self->csId = self->actor.csId;
    if (self->csId == 0) {
        Actor_Kill(&self->actor);
    }
    EnBombers2_SetupAwaitTalk(self);
}
#endif
}
