/* armcc 5.04 b82. NON_MATCHING: see the function. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Door_Shutter/z_door_shutter.c.
 * func_808A1548, in its own unit: z_door_shutter.cpp already inlines its own DoorShutter_SetupAction.
 * func_808A1478 and DoorShutter_SetupAction are static because the game inlines them. CutsceneManager_IsNext and
 * CutsceneManager_Queue take MM3D's second argument (0 and 1). */
#include "game/actors/Door_Shutter/z_door_shutter.h"

extern "C" {

#ifdef NON_MATCHING
// 3 words off, same length. The folded 1.0f - arg2 sits in s0 and unk_168 in s1; the game has them the other way
// round, so the vcmp differs. Reversing the compare and writing the compare against 0.0f both stayed off.
static void DoorShutter_SetupAction(DoorShutter* self, DoorShutterActionFunc actionFunc) {
    self->actionFunc = actionFunc;
    self->unk_167 = 0;
}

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

void func_808A1548(DoorShutter* self, PlayState* play) {
    if (func_808A1478(self, play, 1.0f)) {
        if (Flags_GetSwitch(play, DOORSHUTTER_GET_SWITCH_FLAG(&self->slidingDoor.dyna.actor))) {
            self->csId = self->slidingDoor.dyna.actor.csId;
            if (CutsceneManager_IsNext(self->csId, 0)) {
                CutsceneManager_StartWithPlayerCs(self->csId, &self->slidingDoor.dyna.actor);
                DoorShutter_SetupAction(self, func_808A1784);
                self->unk_167 = -1;
            } else {
                CutsceneManager_Queue(self->csId, 1);
            }
        } else if (func_808A0E28(self, play) != 0) {
            Player* player = GET_PLAYER(play);

            player->doorType = PLAYER_DOORTYPE_TALKING;
            player->doorActor = &self->slidingDoor.dyna.actor;
            self->slidingDoor.dyna.actor.textId = 0x1800;
            func_80122F28(player);
        }
    }
}
#endif
}
