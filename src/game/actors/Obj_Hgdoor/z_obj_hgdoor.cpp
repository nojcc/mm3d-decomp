/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Hgdoor/z_obj_hgdoor.c. Function bodies as mm's but for `this`, which is `self` in C++ as
 * in zeldaret/oot3d, the cue test, reversed (the cue's id != cueId), and the door's speed, 0xD05 a frame where mm's is
 * 0x1388. ObjHgdoor_SetupStopCs and ObjHgdoor_Rotate are static: MM3D inlines them. sOpenFlag is placed at its address
 * (symbols/data.csv). */
#include "game/actors/Obj_Hgdoor/z_obj_hgdoor.h"

extern "C" {

void ObjHgdoor_StopCs(ObjHgdoor* self, PlayState* play);

static s16 sOpenFlag = 0;

static void ObjHgdoor_SetupStopCs(ObjHgdoor* self) {
    self->timer = 0;
    self->actionFunc = ObjHgdoor_StopCs;
}

static s32 ObjHgdoor_Rotate(ObjHgdoor* self, PlayState* play) {
    if (self->rotation < 0x5555) {
        self->rotation += 0xD05;
    } else {
        return true;
    }

    return false;
}

void ObjHgdoor_HandleCutscene(ObjHgdoor* self, PlayState* play) {
    s32 cueChannel;

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_483)) {
        cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_483);
        if (play->csCtx.actorCues[cueChannel]->id != self->cueId) {
            self->cueId = play->csCtx.actorCues[cueChannel]->id;
            switch (play->csCtx.actorCues[cueChannel]->id) {
                case 1:
                    Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_WOOD_DOOR_OPEN_SPEEDY);
                    if ((self->dyna.actor.parent != NULL) && (self->dyna.actor.parent->id == ACTOR_EN_HG)) {
                        self->dyna.actor.parent->colChkInfo.health = 1;
                    }
                    sOpenFlag = 1;
                    break;

                case 2:
                    break;
            }
        }
        if ((sOpenFlag == 1) && ObjHgdoor_Rotate(self, play)) {
            ObjHgdoor_SetupStopCs(self);
        }
    } else {
        self->cueId = 99;
    }
}

static void ObjHgdoor_Open(ObjHgdoor* self) {
    self->dyna.actor.shape.rot.y = self->dyna.actor.home.rot.y;
    if (OBJHGDOOR_IS_RIGHT_DOOR(&self->dyna.actor)) {
        self->dyna.actor.shape.rot.y += self->rotation;
    } else {
        self->dyna.actor.shape.rot.y -= self->rotation;
    }
}

void ObjHgdoor_Update(Actor* thisx, PlayState* play) {
    ObjHgdoor* self = (ObjHgdoor*)thisx;

    self->actionFunc(self, play);
    ObjHgdoor_Open(self);
}
}
