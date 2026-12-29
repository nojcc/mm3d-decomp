/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gm/z_en_gm.c.
 * func_80950DB8, with EnGm_FindActor inlined. `this` is `self`. MM3D's: 0x4020 is cleared from unk_3A4 (0x51B514; mm's
 * 0x20), unk_3C6 is 30 (0x51B528; mm's 20), the script D_006779E4 sets unk_C4F4 of the play state the first time
 * (0x51B540 to 0x51B57C), schedule result 8 is tested too (0x51B5A4), SubS_UpdateFidgetTables is not called, and
 * EnGm_FindActor compares the found actor with the actor, not the other way round (0x51B4B8). */
#include "game/actors/En_Gm/z_en_gm.h"

extern "C" {

static Actor* EnGm_FindActor(EnGm* self, PlayState* play, u8 actorCategory, s16 actorId) {
    Actor* actorIter = NULL;

    while (true) {
        actorIter = SubS_FindActor(play, actorIter, actorCategory, actorId);

        if (actorIter == NULL) {
            break;
        }

        if ((actorIter != &self->actor) && (actorIter->update != NULL)) {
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

void func_80950DB8(EnGm* self, PlayState* play) {
    Vec3f sp40;
    Vec3f sp34;
    Actor* al;

    if (MsgEvent_RunScript(&self->actor, play, self->msgScript, self->msgScriptCallback, &self->msgScriptPos)) {
        SubS_SetOfferMode(&self->unk_3A4, SUBS_OFFER_MODE_ONSCREEN, SUBS_OFFER_MODE_MASK);
        al = EnGm_FindActor(self, play, ACTORCAT_NPC, ACTOR_EN_AL);
        if ((self->scheduleResult == 2) && (al != NULL) && (al->update != NULL)) {
            self->unk_268 = al;
            self->unk_3B8 = FUN_001f7488(60, 60);
        } else {
            self->unk_3A4 &= ~0x4020;
        }
        self->unk_3A4 |= 0x200;
        self->unk_3C6 = 30;
        self->msgScriptPos = 0;
        self->actionFunc = FUN_0036c608;
        if (!(gCommonData.save.unk_12D1 & 0x40) && (self->msgScript == D_006779E4)) {
            play->unk_C4F4 = 0x285;
            gCommonData.save.unk_12D1 |= 0x40;
        }
    } else if ((self->scheduleResult != 1) && (self->scheduleResult != 2) && (self->scheduleResult != 3) &&
               (self->scheduleResult != 5) && (self->scheduleResult != 7) && (self->scheduleResult != 8)) {
        if ((self->unk_268 != NULL) && (self->unk_268->update != NULL)) {
            Math_Vec3f_Copy(&sp40, &self->unk_268->world.pos);
            Math_Vec3f_Copy(&sp34, &self->actor.world.pos);
            Math_ApproachS(&self->actor.shape.rot.y, Math_Vec3f_Yaw(&sp34, &sp40), 4, 0x2AA8);
        }
    }
}
}
