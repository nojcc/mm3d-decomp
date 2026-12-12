/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Char09/z_dm_char09.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: the skeleton updates
 * through FUN_005a916c, which takes the play state, and func_80AB24BC (static: MM3D inlines it) steps its angles by
 * mm's 0xBB8 and 0x1388 times 2/3 (30 frames a second). DmChar09_HandleCutscene compares the cue's id with cueId the
 * other way round and tests the id with `> 1` where mm has `>= 2`. */
#include "game/actors/Dm_Char09/z_dm_char09.h"

extern "C" {

static void func_80AB24BC(DmChar09* self, PlayState* play) {
    self->unk_228 += 0xBB8 * 2 / 3;
    self->unk_22A += 0x1388 * 2 / 3;
    self->unk_204 = Math_SinS(self->unk_228) * 150.0f;
    self->unk_208 = Math_SinS(self->unk_22A) * 150.0f;
    self->unk_20C = Math_SinS(self->unk_228) * 150.0f;
}

void DmChar09_Update(Actor* thisx, PlayState* play) {
    DmChar09* self = (DmChar09*)thisx;

    FUN_005a916c(&self->skelAnime, play);
    self->actionFunc(self, play);
    DmChar09_HandleCutscene(self, play);
    func_80AB24BC(self, play);
    if ((play->csCtx.state != CS_STATE_IDLE) && self->unk_22E && DMCHAR09_GET_100(thisx)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_POSTMAN_WALK);
    }
}

void DmChar09_HandleCutscene(DmChar09* self, PlayState* play) {
    Path* path;
    s32 pad;
    s32 i;
    s32 cueChannel;
    s32 max = 0;
    s32 pathIndex;
    u8 temp = false;

    if (!DMCHAR09_GET_F(&self->actor)) {
        if (play->csCtx.scriptIndex == 1) {
            temp = true;
        }
    } else if (play->csCtx.scriptIndex == 0) {
        temp = true;
    }

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_503) && temp) {
        cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_503);
        if (play->csCtx.actorCues[cueChannel]->id != self->cueId) {
            self->cueId = play->csCtx.actorCues[cueChannel]->id;
            switch (play->csCtx.actorCues[cueChannel]->id) {
                case 2:
                    max = 0;
                    break;

                case 3:
                    max = 1;
                    break;

                case 4:
                    max = 2;
                    break;

                case 5:
                    max = 3;
                    break;

                default:
                    break;
            }

            if (play->csCtx.actorCues[cueChannel]->id > 1) {
                pathIndex = DMCHAR09_GET_PATH_INDEX(&self->actor);
                path = &play->setupPathList[pathIndex];

                for (i = 0; i < max; i++) {
                    pathIndex = path->additionalPathIndex;
                    path = &play->setupPathList[pathIndex];
                }

                self->pathPoints = (Vec3s*)Lib_SegmentedToVirtual(path->points);
                self->unk_214 = path->count;
                self->unk_21C = 0;
                self->unk_218 = path->count - 1;
                self->unk_220 = 1;
                self->unk_22E = true;

                self->speed = (u16)play->csCtx.actorCues[cueChannel]->rot.z * (1.0f / 256.0f);
                self->actionFunc = func_80AB1FDC;
            } else {
                self->unk_22E = false;
                self->actionFunc = DmChar09_DoNothing;
            }
        }
    } else {
        self->cueId = 99;
    }
}
}
