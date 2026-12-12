/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Nb/z_en_nb.c.
 * func_80BC00AC in its own unit: z_en_nb.cpp inlines func_80BC06C4. func_80BC0050 and func_80BBFFD4
 * are inlined. IsNext's second argument is 0 and Queue's is 1. */
#include "game/actors/En_Nb/z_en_nb.h"

extern "C" {

#ifdef NON_MATCHING
// 8 off, same size. The actor stays in r4 and play in r8; the game copies the actor to r8 and keeps play in r9,
// and that second register widens the push.
static s16 func_80BC0050(EnNb* self, s32 numCutscenes) {
    s16 csId = self->actor.csId;
    s32 i;

    for (i = 0; i < numCutscenes; i++) {
        csId = CutsceneManager_GetAdditionalCsId(csId);
    }
    return csId;
}

static s32 func_80BBFFD4(EnNb* self, s16 csId) {
    if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
        CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        CutsceneManager_Queue(csId, 1);
    } else if (CutsceneManager_IsNext(csId, 0)) {
        CutsceneManager_StartWithPlayerCs(csId, &self->actor);
        return true;
    } else {
        CutsceneManager_Queue(csId, 1);
    }
    return false;
}

s32 func_80BC00AC(Actor* thisx, PlayState* play) {
    EnNb* self = (EnNb*)thisx;
    s16 csId = func_80BC0050(self, 0);
    s32 ret = false;

    switch (self->behaviour) {
        case ENNB_BEHAVIOUR_0:
            if (!func_80BBFFD4(self, csId)) {
                break;
            }
        case ENNB_BEHAVIOUR_2:
        case ENNB_BEHAVIOUR_4:
        case ENNB_BEHAVIOUR_6:
        case ENNB_BEHAVIOUR_8:
            Camera_SetTargetActor(Play_GetCamera(play, CutsceneManager_GetCurrentSubCamId(csId)), &self->actor);
            self->behaviour++;
            ret = true;
            break;

        case ENNB_BEHAVIOUR_1:
        case ENNB_BEHAVIOUR_3:
        case ENNB_BEHAVIOUR_5:
        case ENNB_BEHAVIOUR_7:
            if ((self->actor.child != NULL) && (self->actor.child->update != NULL)) {
                Camera_SetTargetActor(Play_GetCamera(play, CutsceneManager_GetCurrentSubCamId(csId)),
                                      self->actor.child);
            }
            self->behaviour++;
            ret = true;
            break;

        case ENNB_BEHAVIOUR_9:
            CutsceneManager_Stop(csId);
            self->behaviour++;
            ret = true;
            break;

        default:
            break;
    }

    return ret;
}
#endif
}
