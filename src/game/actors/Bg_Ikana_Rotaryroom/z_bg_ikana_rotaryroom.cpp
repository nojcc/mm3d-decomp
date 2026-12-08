/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Bg_Ikana_Rotaryroom/z_bg_ikana_rotaryroom.c. Function bodies unchanged but in func_80B819F0:
 * `this` is `self` in C++ as in zeldaret/oot3d, the parameter is declared as the BgIkanaRotaryroom it is rather than
 * cast from Actor (also in func_80B8198C), the cutscene test reads `csId >= 0` (mm: `> CS_ID_NONE`), and MM3D's
 * CutsceneManager_IsNext and CutsceneManager_Queue take a second argument (include/functions.h). func_80B819DC and
 * func_80B81A64 are static here because MM3D inlines them; its timer starts at 38 in MM3D (25 in mm). The quakes' frame
 * counts are also 1.5 times mm's (func_80B81A80's 23 and func_80B81DC8's 15, 29 and 26). func_80B818C8 also takes the
 * BgIkanaRotaryroom rather than casting it from Actor; func_80B81978 is static because MM3D inlines it. */
#include "game/actors/Bg_Ikana_Rotaryroom/z_bg_ikana_rotaryroom.h"
#include "game/actors/Bg_Ikana_Block/z_bg_ikana_block.h"

extern "C" {

void func_80B80358(Vec3f* arg0) {
    arg0->x += (arg0->x >= 0.0f) ? 0.5f : -0.5f;
    arg0->y += (arg0->y >= 0.0f) ? 0.5f : -0.5f;
    arg0->z += (arg0->z >= 0.0f) ? 0.5f : -0.5f;

    arg0->x = (s32)arg0->x;
    arg0->y = (s32)arg0->y;
    arg0->z = (s32)arg0->z;
}

static void func_80B819DC(BgIkanaRotaryroom* self) {
    self->unk_200 = func_80B819F0;
}

void func_80B8198C(BgIkanaRotaryroom* self, PlayState* play) {
    if (self->unk_204.unk_00 == NULL) {
        func_80B819DC(self);
    } else if (((BgIkanaBlock*)self->unk_204.unk_00)->unk_22C & 1) {
        ((BgIkanaBlock*)self->unk_204.unk_00)->unk_22C |= 8;
        func_80B819DC(self);
    }
}

static void func_80B81A64(BgIkanaRotaryroom* self) {
    self->unk_584 = 38;
    self->unk_200 = func_80B81A80;
}

void func_80B819F0(BgIkanaRotaryroom* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        if (self->dyna.actor.csId >= 0) {
            Player_SetCsActionWithHaltedActors(play, &self->dyna.actor, PLAYER_CSACTION_WAIT);
        }
        func_80B81A64(self);
    } else {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
    }
}
static void func_80B81B84(BgIkanaRotaryroom* self) {
    self->unk_584 = 0x3001;
    self->unk_200 = func_80B81BA0;
}

void func_80B81A80(BgIkanaRotaryroom* self, PlayState* play) {
    s32 pad;
    s32 i;
    BgIkanaRotaryroomStruct1* ptr;

    Actor_PlaySfx_Flagged(&self->dyna.actor, NA_SE_EV_EARTHQUAKE);
    self->unk_584--;

    if (self->unk_584 <= 0) {
        func_80B80894(self, play);

        for (i = 0; i < ARRAY_COUNT(self->unk_2D0); i++) {
            ptr = &self->unk_2D0[i];
            if (ptr->unk_00 != NULL) {
                ((EnTorch2*)ptr->unk_00)->state = 3;
            }
        }

        func_80B81B84(self);
    } else if (self->unk_584 == 23) {
        s16 quakeIndex = Quake_Request(GET_ACTIVE_CAM(play), QUAKE_TYPE_3);

        Quake_SetSpeed(quakeIndex, 31536);
        Quake_SetPerturbations(quakeIndex, 6, 0, 100, 0);
        Quake_SetDuration(quakeIndex, 22);
    }
}
void func_80B81DC8(Actor* thisx, PlayState* play) {
    s32 pad;
    BgIkanaRotaryroom* self = (BgIkanaRotaryroom*)thisx;

    if (self->unk_584 > 15) {
        Actor_PlaySfx_Flagged(&self->dyna.actor, NA_SE_EV_EARTHQUAKE);
    }
    self->unk_584--;

    if (self->unk_584 <= 0) {
        CutsceneManager_Stop(self->dyna.actor.csId);
        func_80B818B4(self);
    } else if (self->unk_584 == 29) {
        s16 quakeIndex = Quake_Request(GET_ACTIVE_CAM(play), QUAKE_TYPE_3);

        Quake_SetSpeed(quakeIndex, 20000);
        Quake_SetPerturbations(quakeIndex, 5, 0, 40, 60);
        Quake_SetDuration(quakeIndex, 26);
    }
}

static void func_80B81978(BgIkanaRotaryroom* self) {
    self->unk_200 = func_80B8198C;
}

void func_80B818C8(BgIkanaRotaryroom* self, PlayState* play) {
    s32 switchFlag;

    if (self->collider.base.acFlags & AC_HIT) {
        self->collider.base.acFlags &= ~AC_HIT;
        switchFlag = BGIKANAROTARYROOM_GET_SWITCH_FLAG_1(&self->dyna.actor);
        if (Flags_GetSwitch(play, switchFlag)) {
            Flags_UnsetSwitch(play, switchFlag);
        } else {
            Flags_SetSwitch(play, switchFlag);
        }
        func_80B81978(self);
    } else {
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }
}
}
