/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Al/z_en_al.c.
 * func_80BDE7FC, with func_80BDE408 and func_80BDE484 inlined. `this` is `self`. MM3D's: CutsceneManager_IsNext takes 0
 * (0x2B3B7C) and CutsceneManager_Queue takes 1 (0x2B3BEC). */
#include "game/actors/En_Al/z_en_al.h"

extern "C" {

static s32 func_80BDE408(EnAl* self, s16 csId) {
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

static s16 func_80BDE484(EnAl* self, s32 numCutscenes) {
    s16 csId = self->actor.csId;
    s32 i;

    for (i = 0; i < numCutscenes; i++) {
        csId = CutsceneManager_GetAdditionalCsId(csId);
    }

    return csId;
}

s32 func_80BDE7FC(Actor* thisx, PlayState* play) {
    EnAl* self = (EnAl*)thisx;
    s16 csId = func_80BDE484(self, 0);
    s32 ret = false;

    switch (self->unk_4E6) {
        case 0:
            if (!func_80BDE408(self, csId)) {
                break;
            }
        case 2:
        case 4:
        case 6:
        case 8:
            if ((self->actor.child != NULL) && (self->actor.child->update != NULL)) {
                Camera_SetTargetActor(Play_GetCamera(play, CutsceneManager_GetCurrentSubCamId(csId)),
                                      self->actor.child);
            }
            self->unk_4E6++;
            ret = true;
            break;

        case 1:
        case 3:
        case 5:
        case 7:
            Camera_SetTargetActor(Play_GetCamera(play, CutsceneManager_GetCurrentSubCamId(csId)), &self->actor);
            self->unk_4E6++;
            ret = true;
            break;

        case 9:
            CutsceneManager_Stop(csId);
            self->unk_4E6++;
            ret = true;
            break;

        default:
            break;
    }

    return ret;
}
}
