/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Elf_Msg3/z_elf_msg3.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the second argument MM3D's
 * CutsceneManager_IsNext and CutsceneManager_Queue take (include/functions.h). ElfMsg3_Init (NON_MATCHING) clears
 * MM3D's model first and inlines func_80A2CD1C and ElfMsg3_SetupAction (static). func_80A2CF7C inlines func_80A2CF50,
 * which is static here, and tests player->actor.world.pos.y >= world.pos.y where mm tests world.pos.y <= the player's.
 */
#include "game/actors/Elf_Msg3/z_elf_msg3.h"
#include "game/actors/En_Elf/z_en_elf.h"

extern "C" {

#ifdef NON_MATCHING
// ElfMsg3_Init: play and the constant 0x7F swap r6 and r7.
static InitChainEntry sInitChain[] = {
    ICHAIN_VEC3F_DIV1000(scale, 1000, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDistance, 1000, ICHAIN_STOP),
};

static void ElfMsg3_SetupAction(ElfMsg3* self, ElfMsg3ActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

static s32 func_80A2CD1C(ElfMsg3* self, PlayState* play) {
    if ((self->actor.home.rot.y > 0) && (self->actor.home.rot.y <= 0x80) &&
        Flags_GetSwitch(play, self->actor.home.rot.y - 1)) {
        if (ELFMSG3_GET_SWITCH_FLAG(&self->actor) != 0x7F) {
            Flags_SetSwitch(play, ELFMSG3_GET_SWITCH_FLAG(&self->actor));
        }
        Actor_Kill(&self->actor);
        return true;
    }
    if (self->actor.home.rot.y == 0x81) {
        if (Flags_GetClear(play, self->actor.room)) {
            if (ELFMSG3_GET_SWITCH_FLAG(&self->actor) != 0x7F) {
                Flags_SetSwitch(play, ELFMSG3_GET_SWITCH_FLAG(&self->actor));
            }
            Actor_Kill(&self->actor);
            return true;
        }
    }
    if (ELFMSG3_GET_SWITCH_FLAG(&self->actor) == 0x7F) {
        return false;
    }
    if (Flags_GetSwitch(play, ELFMSG3_GET_SWITCH_FLAG(&self->actor))) {
        Actor_Kill(&self->actor);
        return true;
    }
    return false;
}

void ElfMsg3_Init(Actor* thisx, PlayState* play) {
    ElfMsg3* self = (ElfMsg3*)thisx;

    self->model = NULL;
    if (!func_80A2CD1C(self, play)) {
        Actor_ProcessInitChain(&self->actor, sInitChain);
        if (ABS_ALT(self->actor.home.rot.x) == 0) {
            self->actor.scale.z = 0.4f;
            self->actor.scale.x = 0.4f;
        } else {
            self->actor.scale.x = self->actor.scale.z = ABS_ALT(self->actor.home.rot.x) * 0.04f;
        }
        if (self->actor.home.rot.z == 0) {
            self->actor.scale.y = 0.4f;
        } else {
            self->actor.scale.y = self->actor.home.rot.z * 0.04f;
        }
        ElfMsg3_SetupAction(self, func_80A2CF7C);
        self->actor.shape.rot.x = self->actor.shape.rot.y = self->actor.shape.rot.z = 0;
    }
}
#endif

#ifdef NON_MATCHING
// func_80A2CF7C: VFP registers in the x and z tests (the game loads world.pos.x into s3 and the scaled range into s2,
// and multiplies scale.z before the z difference).
static s32 func_80A2CF50(ElfMsg3* self) {
    if (ELFMSG3_GET_8000(&self->actor)) {
        return ELFMSG3_GET_FF(&self->actor) + 0x200;
    }
    return -0x200 - ELFMSG3_GET_FF(&self->actor);
}

void func_80A2CF7C(ElfMsg3* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    EnElf* tatl = (EnElf*)player->tatlActor;

    if (((((player->tatlActor != NULL) &&
           (fabsf(player->actor.world.pos.x - self->actor.world.pos.x) < (100.0f * self->actor.scale.x))) &&
          (player->actor.world.pos.y >= self->actor.world.pos.y)) &&
         ((player->actor.world.pos.y - self->actor.world.pos.y) < (100.0f * self->actor.scale.y))) &&
        (fabsf(player->actor.world.pos.z - self->actor.world.pos.z) < (100.0f * self->actor.scale.z))) {
        player->tatlTextId = func_80A2CF50(self);
        CutsceneManager_Queue(CS_ID_GLOBAL_TALK, 0);
        tatl->elfMsg = &self->actor;
        if (self->actor.csId == CS_ID_NONE) {
            self->actor.csId = CS_ID_GLOBAL_TALK;
        }
        if ((player->tatlTextId < 0) && (self->actor.home.rot.x < 0)) {
            if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_DOOR) {
                CutsceneManager_Stop(CS_ID_GLOBAL_DOOR);
                CutsceneManager_Queue(self->actor.csId, 1);
            } else if (CutsceneManager_IsNext(self->actor.csId, 0)) {
                CutsceneManager_Start(self->actor.csId, &self->actor);
                func_800E0348(play->cameraPtrs[CAM_ID_MAIN]);
            } else {
                CutsceneManager_Queue(self->actor.csId, 1);
            }
        }
    }
}
#endif

// 0x38EB5C, mm's ElfMsg3_Destroy by the destroy slot of the actor's profile (0x66E7EC); mm's is empty, MM3D's frees the
// model.
void FUN_0038eb5c(Actor* thisx, PlayState* play) {
    ElfMsg3* self = (ElfMsg3*)thisx;

    func_0048E654(&self->model);
}
} // extern "C"
