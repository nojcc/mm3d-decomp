/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_An/z_en_an.c.
 * EnAn_MsgEvent_AttendGoron and EnAn_MsgEvent_ReceiveLetterFromPostman, with EnAn_ChangeCutscene and EnAn_GetCsId,
 * which the game inlines. `this` is `self`; unk_FB0 is mm's msgEventState. MM3D's: CutsceneManager_IsNext also takes 0
 * (0x2B37C8, 0x2B3C90) and CutsceneManager_Queue 1 (0x2B3814, 0x2B3CDC). Camera_SetTargetActor, the one call that takes
 * the whole actor, takes thisx where mm passes &this->actor (0x2B3800, 0x2B3CC8). */
#include "game/actors/En_An/z_en_an.h"

extern "C" {

static s32 EnAn_ChangeCutscene(EnAn* self, s16 csId) {
    s32 ret = false;

    if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
        CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        CutsceneManager_Queue(csId, 1);
    } else if (CutsceneManager_IsNext(csId, 0)) {
        CutsceneManager_StartWithPlayerCs(csId, &self->actor);
        ret = true;
    } else {
        CutsceneManager_Queue(csId, 1);
    }

    return ret;
}

static s16 EnAn_GetCsId(EnAn* self, s32 numCutscenes) {
    s16 csId = self->actor.csId;
    s32 i;

    for (i = 0; i < numCutscenes; i++) {
        csId = CutsceneManager_GetAdditionalCsId(csId);
    }

    return csId;
}

s32 EnAn_MsgEvent_AttendGoron(Actor* thisx, PlayState* play) {
    EnAn* self = (EnAn*)thisx;
    s16 csId = EnAn_GetCsId(self, 0);
    s32 ret = false;

    switch (self->unk_FB0) {
        case 0:
            ret = false;
            if (!EnAn_ChangeCutscene(self, csId)) {
                break;
            }
            FALLTHROUGH;
        case 2:
        case 4:
            Camera_SetTargetActor(Play_GetCamera(play, CutsceneManager_GetCurrentSubCamId(csId)), thisx);
            ret = true;
            self->unk_FB0++;
            break;

        case 1:
        case 3:
            if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_RECEIVED_ROOM_KEY) && (self->unk_FB0 == 3)) {
                CutsceneManager_Stop(csId);
                self->unk_FB0 = 5;
            } else if ((self->actor.child != NULL) && (self->actor.child->update != NULL)) {
                Camera_SetTargetActor(Play_GetCamera(play, CutsceneManager_GetCurrentSubCamId(csId)),
                                      self->actor.child);
            }
            self->unk_FB0++;
            ret = true;
            break;

        case 5:
            CutsceneManager_Stop(csId);
            ret = true;
            self->unk_FB0++;
            break;

        default:
            break;
    }

    return ret;
}

s32 EnAn_MsgEvent_ReceiveLetterFromPostman(Actor* thisx, PlayState* play) {
    EnAn* self = (EnAn*)thisx;
    s16 csId = EnAn_GetCsId(self, 0);
    s32 ret = false;

    switch (self->unk_FB0) {
        case 0:
            ret = false;
            if (!EnAn_ChangeCutscene(self, csId)) {
                break;
            }
            FALLTHROUGH;
        case 2:
        case 4:
        case 6:
            Camera_SetTargetActor(Play_GetCamera(play, CutsceneManager_GetCurrentSubCamId(csId)), thisx);
            ret = true;
            self->unk_FB0++;
            break;

        case 1:
        case 3:
        case 5:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_LISTENED_ANJU_POSTMAN_CONVERSATION) && (self->unk_FB0 == 3)) {
                CutsceneManager_Stop(csId);
            } else if ((self->actor.child != NULL) && (self->actor.child->update != NULL)) {
                Camera_SetTargetActor(Play_GetCamera(play, CutsceneManager_GetCurrentSubCamId(csId)),
                                      self->actor.child);
            }
            self->unk_FB0++;
            ret = true;
            break;

        case 7:
            CutsceneManager_Stop(csId);
            ret = true;
            self->unk_FB0++;
            break;

        default:
            break;
    }

    return ret;
}
}
