/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Demo/z_obj_demo.c.
 * ObjDemo_Init, func_80983704 and ObjDemo_Update. `this` is `self`. The switch is the whole params halfword, and 0xFF
 * leaves the actor alive. func_80983634 is static (MM3D inlines it): AudioSeq_GetActiveSeqId is FUN_0018eab8 and
 * SEQCMD_STOP_SEQUENCE is SeqPlayerMgr's StopSequence with 1 frame. SEQCMD_PLAY_SEQUENCE is FUN_0015d050. */
#include "game/actors/Obj_Demo/z_obj_demo.h"
#include "sound/seq_player_mgr.h"

extern "C" {

static void func_80983634(PlayState* play) {
    if ((play->sceneNum == SCENE_CASTLE) && (FUN_0018eab8(SEQ_PLAYER_BGM_MAIN) == NA_BGM_IKANA_CASTLE)) {
        SeqPlayerMgr::Get().StopSequence(SEQ_PLAYER_BGM_MAIN, 1, 1);
    }
}

#ifdef NON_MATCHING
// 19 words off: the game loads the params byte into r0 before it moves play to r5 and masks it into r1; armcc loads it
// straight into r1, and the registers differ from there.
void ObjDemo_Init(Actor* thisx, PlayState* play) {
    ObjDemo* self = (ObjDemo*)thisx;

    thisx->params = OBJDEMO_GET_SWITCH_FLAG_MASK(thisx);
    if ((OBJDEMO_GET_SWITCH_FLAG(thisx) != 0xFF) && Flags_GetSwitch(play, OBJDEMO_GET_SWITCH_FLAG(thisx))) {
        Actor_Kill(&self->actor);
        return;
    }
    if (thisx->shape.rot.x < 0) {
        self->unk_148 = 1;
        thisx->shape.rot.x = -thisx->shape.rot.x;
    }
    if (thisx->shape.rot.x == 0) {
        self->xzRange = 80.0f;
    } else {
        self->xzRange = thisx->shape.rot.x * 4.0f;
        thisx->shape.rot.x = 0;
        thisx->world.rot.x = 0;
    }
    if (thisx->shape.rot.z == 0) {
        self->yRange = 60.0f;
    } else {
        self->yRange = thisx->shape.rot.z * 4.0f;
        thisx->shape.rot.z = 0;
        thisx->world.rot.z = 0;
    }
    func_80983634(play);
    self->actionFunc = func_80983678;
}
#endif

void func_80983704(ObjDemo* self, PlayState* play) {
    if ((self->unk_148 == 1) && (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_DOOR)) {
        CutsceneManager_Stop(CS_ID_GLOBAL_DOOR);
        CutsceneManager_Queue(self->actor.csId, 1);
    } else {
        if (CutsceneManager_IsNext(self->actor.csId, 0)) {
            if (self->unk_148 == 1) {
                CutsceneManager_Start(self->actor.csId, &self->actor);
                func_800E0348(play->cameraPtrs[CAM_ID_MAIN]);
            } else {
                CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
            }
            if (play->sceneNum == SCENE_CASTLE) {
                FUN_0015d050(NA_BGM_IKANA_CASTLE);
            }
            self->actor.csId = CutsceneManager_GetAdditionalCsId(self->actor.csId);
            if (self->actor.csId == CS_ID_NONE) {
                if (OBJDEMO_GET_SWITCH_FLAG(&self->actor) != 0xFF) {
                    Flags_SetSwitch(play, OBJDEMO_GET_SWITCH_FLAG(&self->actor));
                }
                Actor_Kill(&self->actor);
            }
        } else {
            CutsceneManager_Queue(self->actor.csId, 1);
            func_80983634(play);
        }
    }
}

void ObjDemo_Update(Actor* thisx, PlayState* play) {
    ObjDemo* self = (ObjDemo*)thisx;

    if ((self->actor.params != 0xFF) && Flags_GetSwitch(play, self->actor.params)) {
        Actor_Kill(&self->actor);
        return;
    }
    self->actionFunc(self, play);
}
}
