/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_An/z_en_an.c.
 * FUN_00348c10, mm's EnAn_FollowSchedule, with EnAn_FindActor and EnAn_FindLookAtActor inlined. `this` is `self`.
 * FUN_002edc74 is mm's EnAn_ProcessScheduleOutput and FUN_003715b4 its EnAn_HandleSchedule. MM3D's: the actor to look
 * at is found before scheduleResult changes (0x348D0C to 0x348D3C), and the actor is compared with this one the other
 * way round (0x348D9C). */
#include "game/actors/En_An/z_en_an.h"

extern "C" {

static Actor* EnAn_FindActor(EnAn* self, PlayState* play, u8 actorCategory, s16 actorId) {
    Actor* actorIter = NULL;

    while (true) {
        actorIter = SubS_FindActor(play, actorIter, actorCategory, actorId);

        if (actorIter == NULL) {
            break;
        }

        if (((EnAn*)actorIter != self) && (actorIter->update != NULL)) {
            break;
        }

        if (actorIter->next == NULL) {
            actorIter = NULL;
            break;
        }

        actorIter = actorIter->next;
    }

    return actorIter;
}

static Actor* EnAn_FindLookAtActor(EnAn* self, PlayState* play) {
    Actor* actor;

    switch (self->scheduleResult) {
        case ANJU_SCH_GIVE_LUNCH_TO_GRANNY:
            actor = EnAn_FindActor(self, play, ACTORCAT_NPC, ACTOR_EN_NB);
            break;

        case ANJU_SCH_RECEIVE_LETTER_FROM_POSTMAN:
            actor = EnAn_FindActor(self, play, ACTORCAT_NPC, ACTOR_EN_PM);
            break;

        case ANJU_SCH_ATTEND_GORON:
            actor = EnAn_FindActor(self, play, ACTORCAT_NPC, ACTOR_EN_IG);
            break;

        default:
            actor = &GET_PLAYER(play)->actor;
            break;
    }

    return actor;
}

void FUN_00348c10(EnAn* self, PlayState* play) {
    ScheduleOutput scheduleOutput;

    self->timePathTimeSpeed = R_TIME_SPEED + gCommonData.save.timeSpeedOffset;

    if (!ENAN_GET_8000(&self->actor) && !self->unk_3C0 &&
        CHECK_WEEKEVENTREG(WEEKEVENTREG_COUPLES_MASK_CUTSCENE_FINISHED)) {
        Actor_Kill(&self->actor);
        return;
    }

    if (self->unk_3C0) {
        scheduleOutput.result = ANJU_SCH_WITH_KAFEI;
        if (self->scheduleResult != ANJU_SCH_WITH_KAFEI) {
            FUN_002edc74(self, play, &scheduleOutput);
        }
    } else if (!Schedule_RunScript(play, D_0066F072, &scheduleOutput) ||
               ((self->scheduleResult != scheduleOutput.result) && !FUN_002edc74(self, play, &scheduleOutput))) {
        self->actor.shape.shadowDraw = NULL;
        self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
        scheduleOutput.result = ANJU_SCH_NONE;
    } else {
        self->actor.shape.shadowDraw = ActorShadow_DrawCircle;
        self->actor.flags |= ACTOR_FLAG_ATTENTION_ENABLED;
    }

    self->lookAtActor = EnAn_FindLookAtActor(self, play);
    self->scheduleResult = scheduleOutput.result;
    FUN_003715b4(self, play);
}
}
