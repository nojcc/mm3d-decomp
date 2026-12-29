/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dno/z_en_dno.c.
 * func_80A725E0, in its own unit: func_80A72598 (z_en_dno_2.cpp) calls it out of line. `this` is `self`.
 * FUN_002c9418 is mm's func_80A725F8.
 * func_80A724B8 (NON_MATCHING), with func_80A71424 and func_80A725E0 inlined. MM3D's: Tatl speaks up once the race can
 * start, talking about it queues a notebook event, and he talks from 120 away (mm's 60). */
#include "game/actors/En_Dno/z_en_dno.h"
#include "game/actors/En_Elf/z_en_elf.h"

extern "C" {

void func_80A725E0(EnDno* self, PlayState* play) {
    self->actionFunc = FUN_002c9418;
}

#ifdef NON_MATCHING
// About 36 words off: registers, and the test of the turn. mm has func_80A71424 external; the game has no copy of it.
static s32 func_80A71424(s16* arg0, s16 arg1, s16 yawToPlayer, s16 rotY, s16 arg4, s16 arg5) {
    s16 temp_v0 = yawToPlayer - rotY;
    s32 ret;

    if (arg4 >= ABS(temp_v0)) {
        ret = Math_ScaledStepToS(arg0, arg1 + temp_v0, arg5);
    } else {
        ret = Math_ScaledStepToS(arg0, arg1, arg5);
    }

    return ret;
}

void func_80A724B8(EnDno* self, PlayState* play) {
    if (self->actor.xzDistToPlayer < 120.0f) {
        func_80A71424(&self->unk_466, 0, self->actor.yawTowardsPlayer, self->actor.home.rot.y, 0x2000, 0x2D8);
    }

    if (Flags_GetSwitch(play, EN_DNO_GET_RACE_STARTED_SWITCH_FLAG(&self->actor)) &&
        !CHECK_WEEKEVENTREG(WEEKEVENTREG_93_02) && !(gCommonData.save.unk_12C8 & 0x20)) {
        EnElf* tatl = (EnElf*)GET_PLAYER(play)->tatlActor;

        GET_PLAYER(play)->tatlTextId = -0xA3B;
        CutsceneManager_Queue(CS_ID_GLOBAL_TALK, 0);
        tatl->elfMsg = &self->actor;
    }

    if ((GET_PLAYER(play)->stateFlags1 & PLAYER_STATE1_TALKING) && (Message_GetCurrentTextId() == 0xA3B) &&
        !FUN_0048b9d8(play, 0x125)) {
        Message_BombersNotebookQueueEvent(play, 0x125, 0xA3B);
    }

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        func_80A725E0(self, play);
    } else if (self->actor.xzDistToPlayer < 120.0f) {
        Actor_OfferTalk(&self->actor, play, 120.0f);
    }
}
#endif
}
