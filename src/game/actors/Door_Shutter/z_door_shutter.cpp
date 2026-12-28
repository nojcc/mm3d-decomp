/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Door_Shutter/z_door_shutter.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, Flags_GetClearTemp as
 * FUN_00503ab4, and MM3D's second arguments to CutsceneManager_IsNext and CutsceneManager_Queue;
 * DoorShutter_SetupAction is static because MM3D inlines it, as is func_808A0900, whose yaw difference is a local
 * (`s16 yaw`, as mm's DoorShutter_Draw writes it) where mm's func_808A0900 writes BINANG_SUB inside ABS_ALT. */
#include "game/actors/Door_Shutter/z_door_shutter.h"

extern "C" {

static void DoorShutter_SetupAction(DoorShutter* self, DoorShutterActionFunc actionFunc) {
    self->actionFunc = actionFunc;
    self->unk_167 = 0;
}

void func_808A0F88(DoorShutter* self, PlayState* play) {
    if (Flags_GetClear(play, self->slidingDoor.dyna.actor.room) ||
        FUN_00503ab4(play, self->slidingDoor.dyna.actor.room)) {
        self->csId = self->slidingDoor.dyna.actor.csId;
        if (self->doorType == DOORSHUTTER_TYPE_7) {
            if (self->csId != CS_ID_NONE) {
                self->csId = CutsceneManager_GetAdditionalCsId(self->csId);
            }
        }

        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_StartWithPlayerCs(self->csId, &self->slidingDoor.dyna.actor);
            Flags_SetClear(play, self->slidingDoor.dyna.actor.room);
            DoorShutter_SetupAction(self, func_808A1784);
            self->unk_167 = -1;
        } else {
            CutsceneManager_Queue(self->csId, 1);
        }
    } else if (func_808A0E28(self, play) != 0) {
        Player* player = GET_PLAYER(play);

        player->doorType = PLAYER_DOORTYPE_TALKING;
        player->doorActor = &self->slidingDoor.dyna.actor;
        self->slidingDoor.dyna.actor.textId = 0x1801;
        func_80122F28(player);
    }
}

static s32 func_808A0900(DoorShutter* self, PlayState* play) {
    TransitionActorEntry* transitionEntry =
        &play->transitionActors.list[DOOR_GET_TRANSITION_ID(&self->slidingDoor.dyna.actor)];
    s8 frontRoom = transitionEntry->sides[0].room;

    if (frontRoom == transitionEntry->sides[1].room) {
        s16 yaw = self->slidingDoor.dyna.actor.shape.rot.y - self->slidingDoor.dyna.actor.yawTowardsPlayer;

        if (ABS_ALT(yaw) < 0x4000) {
            frontRoom = -1;
        }
    }
    return frontRoom == self->slidingDoor.dyna.actor.room;
}

s32 DoorShutter_SetupDoor(DoorShutter* self, PlayState* play) {
    ShutterObjectInfo* sp24 = &D_808A2180[self->unk_163];
    s32 doorType = self->doorType;

    if (doorType != DOORSHUTTER_TYPE_4) {
        if (func_808A0900(self, play)) {
            if ((doorType == DOORSHUTTER_TYPE_7) || (doorType == DOORSHUTTER_TYPE_6)) {
                doorType = DOORSHUTTER_TYPE_1;
            } else if (doorType == DOORSHUTTER_TYPE_BOSS_DOOR) {
                doorType = DOORSHUTTER_TYPE_3;
            } else {
                doorType = DOORSHUTTER_TYPE_0;
            }
        }
    }

    if (doorType == DOORSHUTTER_TYPE_0) {
        self->unk_164 = sp24->index1;
    } else {
        self->unk_164 = sp24->index2;
    }

    if (doorType == DOORSHUTTER_TYPE_1) {
        if (!Flags_GetClear(play, self->slidingDoor.dyna.actor.room)) {
            DoorShutter_SetupAction(self, func_808A0F88);
            self->unk_168 = 1.0f;
            return true;
        }
    } else if ((doorType == DOORSHUTTER_TYPE_2) || (doorType == DOORSHUTTER_TYPE_7)) {
        if (!Flags_GetSwitch(play, DOORSHUTTER_GET_SWITCH_FLAG(&self->slidingDoor.dyna.actor))) {
            DoorShutter_SetupAction(self, func_808A1548);
            self->unk_168 = 1.0f;
            return true;
        }
        DoorShutter_SetupAction(self, func_808A1618);
        return false;
    } else if (doorType == DOORSHUTTER_TYPE_3) {
        DoorShutter_SetupAction(self, func_808A1080);
        self->unk_168 = 1.0f;
        return false;
    }
    DoorShutter_SetupAction(self, func_808A1090);
    return false;
}

#ifdef NON_MATCHING
// func_808A1784, with func_808A1478 inlined: 10 words off. The game copies self into r1 for func_800F22C4 on entry
// (armcc moves it just before the call), and loads unk_168 into s1 and 1.0f into s0 where armcc swaps them (either
// side of the comparison, and with the helper after its caller).
static s32 func_808A1478(DoorShutter* self, PlayState* play, f32 arg2) {
    f32 temp = 1.0f - arg2;

    if (temp == self->unk_168) {
        if (arg2 == 1.0f) {
            Actor_PlaySfx(&self->slidingDoor.dyna.actor, NA_SE_EV_METALDOOR_CLOSE);
        } else {
            Actor_PlaySfx(&self->slidingDoor.dyna.actor, NA_SE_EV_METALDOOR_OPEN);
        }

        if ((self->csId != CS_ID_NONE) && (CutsceneManager_GetCurrentCsId() == self->csId)) {
            Player_SetCsAction(play, &self->slidingDoor.dyna.actor, PLAYER_CSACTION_1);
        }
    }

    if (Math_StepToF(&self->unk_168, arg2, 0.2f)) {
        return true;
    }
    return false;
}

void func_808A1784(DoorShutter* self, PlayState* play) {
    if (self->unk_167 != 0) {
        if (func_800F22C4(self->csId, &self->slidingDoor.dyna.actor) != 0) {
            if (self->unk_167 < 0) {
                if ((play->frames % 2) != 0) {
                    self->unk_167++;
                }
            } else {
                self->unk_167--;
            }
        }
    } else if (func_808A1478(self, play, 0.0f)) {
        u8 doorType = self->doorType;

        if ((doorType != DOORSHUTTER_TYPE_0) && (doorType != DOORSHUTTER_TYPE_1) &&
            (((doorType != DOORSHUTTER_TYPE_7) && (doorType != DOORSHUTTER_TYPE_6)) || !func_808A0900(self, play))) {
            DoorShutter_SetupAction(self, func_808A1618);
        } else {
            DoorShutter_SetupAction(self, func_808A1090);
        }
        Audio_RestorePrevBgm(play);
    }
}
#endif
}
