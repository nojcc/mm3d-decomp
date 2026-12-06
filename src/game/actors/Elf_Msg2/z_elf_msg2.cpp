/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Elf_Msg2/z_elf_msg2.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. MM3D tests bit 0 of
 * home.rot.z where mm tests it against 1, reads the switch flag as (params >> 8) & 0x7F (ELFMSG2_GET_SWITCH_FLAG),
 * tests home.rot.x <= 7 where mm tests < 8, and passes the second argument its CutsceneManager_IsNext and
 * CutsceneManager_Queue take (include/functions.h); ElfMsg2_SetupAction and func_8096EE50 are static here because MM3D
 * inlines them. sInitChain is placed at its address (symbols/data.csv). */
#include "game/actors/Elf_Msg2/z_elf_msg2.h"

extern "C" {

static InitChainEntry sInitChain[] = {
    ICHAIN_VEC3F_DIV1000(scale, 200, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDistance, 1000, ICHAIN_STOP),
};

static void ElfMsg2_SetupAction(ElfMsg2* self, ElfMsg2ActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

static s32 func_8096EE50(ElfMsg2* self) {
    return ELFMSG2_GET_FF(&self->actor) + 0x200;
}

void ElfMsg2_Init(Actor* thisx, PlayState* play) {
    ElfMsg2* self = (ElfMsg2*)thisx;

    if (!func_8096EC4C(self, play)) {
        if ((self->actor.home.rot.x > 0) && (self->actor.home.rot.x <= 7)) {
            self->actor.attentionRangeType = self->actor.home.rot.x - 1;
        }
        Actor_ProcessInitChain(&self->actor, sInitChain);
        if (self->actor.home.rot.y < 0) {
            ElfMsg2_SetupAction(self, func_8096EFD0);
        } else {
            ElfMsg2_SetupAction(self, func_8096EF98);
            self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_TALK_WITH_C_UP);
            self->actor.textId = func_8096EE50(self);
        }
        self->actor.shape.rot.z = 0;
        self->actor.shape.rot.x = self->actor.shape.rot.y = self->actor.shape.rot.z;
    }
}

void func_8096EE64(ElfMsg2* self, PlayState* play) {
    if (Actor_TextboxIsClosing(&self->actor, play)) {
        if (self->actor.csId != CS_ID_NONE) {
            if (CutsceneManager_GetCurrentCsId() == self->actor.csId) {
                CutsceneManager_Stop(self->actor.csId);
            }
        }

        if (!(self->actor.home.rot.z & 1)) {
            Actor_Kill(&self->actor);
            if (ELFMSG2_GET_SWITCH_FLAG(&self->actor) != 0x7F) {
                Flags_SetSwitch(play, ELFMSG2_GET_SWITCH_FLAG(&self->actor));
            }
            return;
        }

        ElfMsg2_SetupAction(self, func_8096EF98);
    } else if ((self->actor.csId != CS_ID_NONE) && (CutsceneManager_GetCurrentCsId() != self->actor.csId)) {
        if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
            CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
            CutsceneManager_Queue(self->actor.csId, 1);
        } else if (CutsceneManager_IsNext(self->actor.csId, 0)) {
            CutsceneManager_Start(self->actor.csId, &self->actor);
        } else {
            CutsceneManager_Queue(self->actor.csId, 1);
        }
    }
}
}
