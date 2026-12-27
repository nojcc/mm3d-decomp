/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Lift_Nuts/z_en_lift_nuts.c.
 * MM3D's: the stick magnitudes are 10, 85 and 90 (mm's 10, 40 and 80), each times 2/3.
 * isOverrideInputOn and overrideInput are PlayState fields (include/z3Dplay.h).
 * EnLiftNuts_GiveReward queues MM3D's Bombers' Notebook events when the reward is taken: 0x86 to 0x89 on the third
 * day after two wins, with 12 (GI_HEART_PIECE) as the third argument when the heart piece is new and 0xCF
 * otherwise, else the day's two events (0x82 to 0x87), then event 25. EnLiftNuts_SetupResumeConversation is static
 * because MM3D inlines it. */
#include "game/actors/En_Lift_Nuts/z_en_lift_nuts.h"

extern "C" {

void EnLiftNuts_MovePlayerToActor(EnLiftNuts* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    f32 distXZ;
    f32 controlStickMagnitude;
    s16 controlStickAngle;
    s16 yaw;
    s16 yawDiff;

    yaw = self->actor.yawTowardsPlayer - 0x8000;
    controlStickAngle = Math_Vec3f_Yaw(&player->actor.world.pos, &self->actor.home.pos);
    yawDiff = controlStickAngle - yaw;
    distXZ = Math_Vec3f_DistXZ(&player->actor.world.pos, &self->actor.home.pos);

    if (self->actor.xzDistToPlayer < distXZ) {
        if (ABS_ALT(yawDiff) < 0x2000) {
            controlStickAngle = (yawDiff > 0) ? (controlStickAngle + 0x2000) : (controlStickAngle - 0x2000);
        }
    }

    if (distXZ < 5.0f) {
        controlStickMagnitude = 10.0f;
    } else if (distXZ < 30.0f) {
        controlStickMagnitude = 85.0f;
    } else {
        controlStickMagnitude = 90.0f;
    }
    controlStickMagnitude = controlStickMagnitude * 2.0f / 3.0f;

    play->isOverrideInputOn = true;
    Actor_SetControlStickData(play, &play->overrideInput, controlStickMagnitude, controlStickAngle);

    if (distXZ < 5.0f) {
        EnLiftNuts_SetupIdle(self, play);
    }
}

static void EnLiftNuts_SetupResumeConversation(EnLiftNuts* self) {
    self->actionFunc = EnLiftNuts_ResumeConversation;
}

#ifdef NON_MATCHING
// 66 words off. It matches with day 1's calls passing getItemId and the calls of days 2 and 3 its value, 0xCF,
// written out, which is steering (CONTRIBUTING section 6).
void EnLiftNuts_GiveReward(EnLiftNuts* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        s32 getItemId = 0xCF;

        self->actor.parent = NULL;
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_WON_DEKU_PLAYGROUND_DAY_1) &&
            CHECK_WEEKEVENTREG(WEEKEVENTREG_WON_DEKU_PLAYGROUND_DAY_2) && (CURRENT_DAY == 3)) {
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_DEKU_PLAYGROUND_HEART_PIECE)) {
                SET_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_DEKU_PLAYGROUND_HEART_PIECE);
                getItemId = GI_HEART_PIECE;
            }
            Message_BombersNotebookQueueEvent(play, 0x86, getItemId);
            Message_BombersNotebookQueueEvent(play, 0x87, getItemId);
            Message_BombersNotebookQueueEvent(play, 0x88, getItemId);
            Message_BombersNotebookQueueEvent(play, 0x89, getItemId);
        } else {
            switch (CURRENT_DAY) {
                case 1:
                    Message_BombersNotebookQueueEvent(play, 0x82, getItemId);
                    Message_BombersNotebookQueueEvent(play, 0x83, getItemId);
                    break;
                case 2:
                    Message_BombersNotebookQueueEvent(play, 0x84, getItemId);
                    Message_BombersNotebookQueueEvent(play, 0x85, getItemId);
                    break;
                case 3:
                    Message_BombersNotebookQueueEvent(play, 0x86, getItemId);
                    Message_BombersNotebookQueueEvent(play, 0x87, getItemId);
                    break;
            }
        }
        Message_BombersNotebookQueueEvent(play, 25, getItemId);
        EnLiftNuts_SetupResumeConversation(self);
    } else if ((self->textId == 0x27F4) && !CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_DEKU_PLAYGROUND_HEART_PIECE)) {
        Actor_OfferGetItem(&self->actor, play, GI_HEART_PIECE, 500.0f, 100.0f);
    } else {
        Actor_OfferGetItem(&self->actor, play, GI_RUPEE_PURPLE, 500.0f, 100.0f);
    }
}
#endif
}
