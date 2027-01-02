/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Al/z_en_al.c.
 * func_80BDE7FC, with func_80BDE408 and func_80BDE484 inlined. `this` is `self`. MM3D's: CutsceneManager_IsNext takes 0
 * (0x2B3B7C) and CutsceneManager_Queue takes 1 (0x2B3BEC).
 * func_80BDEA14 (0x517320), with func_80BDE4E0 and func_80BDE678 inlined. MM3D's: the two turn for up to 30 frames, mm's
 * 20 (0x517424, 0x5174D8), and take both quotients at the test, without mm's `temp` (0x5173F8, 0x5174BC). */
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

static s32 func_80BDE4E0(EnAl* self, s16* arg1, s16 arg2) {
    s32 ret = false;
    s16 sp42;
    Vec3f sp34;
    Vec3f sp28;

    if ((self->unk_368 == NULL) || (self->unk_368->update == NULL)) {
        return true;
    }

    if (arg2 == *arg1) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_CHAIR_ROLL);
        FUN_0028f8dc(self, ENAL_ANIM_3);
        self->unk_4E8 = 0;
        (*arg1)++;
    }

    if ((arg2 + 1) == *arg1) {
        Math_Vec3f_Copy(&sp28, &self->unk_368->world.pos);
        Math_Vec3f_Copy(&sp34, &self->actor.world.pos);
        sp42 = Math_Vec3f_Yaw(&sp34, &sp28);
        self->unk_4E8++;
        if (((self->actor.world.rot.y / 364) != (sp42 / 364)) && (self->unk_4E8 < 30)) {
            Math_ApproachS(&self->actor.world.rot.y, sp42, 3, 0x2AA8);
        } else {
            FUN_0028f8dc(self, ENAL_ANIM_5);
            self->actor.world.rot.y = sp42;
            self->unk_4E8 = 0;
            (*arg1)++;
            ret = true;
        }
    }
    return ret;
}

static s32 func_80BDE678(EnAl* self, s16* arg1, s16 arg2) {
    s32 ret = false;
    s16 sp22;

    if ((self->unk_368 == NULL) || (self->unk_368->update == NULL)) {
        return true;
    }

    if (arg2 == *arg1) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_CHAIR_ROLL);
        FUN_0028f8dc(self, ENAL_ANIM_4);
        self->unk_4E8 = 0;
        (*arg1)++;
    }

    if ((arg2 + 1) == *arg1) {
        sp22 = self->actor.home.rot.y;
        self->unk_4E8++;
        if (((self->actor.world.rot.y / 364) != (sp22 / 364)) && (self->unk_4E8 < 30)) {
            Math_ApproachS(&self->actor.world.rot.y, sp22, 3, 0x2AA8);
        } else {
            FUN_0028f8dc(self, ENAL_ANIM_2);
            self->actor.world.rot.y = sp22;
            self->unk_4E8 = 0;
            (*arg1)++;
            ret = true;
        }
    }
    return ret;
}

s32 func_80BDEA14(Actor* thisx, PlayState* play) {
    EnAl* self = (EnAl*)thisx;
    s32 ret = false;

    switch (self->unk_4E6) {
        case 0:
        case 1:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_75_02)) {
                ret = true;
            } else if (func_80BDE4E0(self, &self->unk_4E6, 0)) {
                ret = true;
            }
            break;

        case 2:
        case 3:
            if (func_80BDE678(self, &self->unk_4E6, 2)) {
                ret = true;
            }
            break;

        default:
            break;
    }

    return ret;
}
}
