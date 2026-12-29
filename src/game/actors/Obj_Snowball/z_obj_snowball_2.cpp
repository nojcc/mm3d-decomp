/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Snowball/z_obj_snowball.c.
 * func_80B0457C is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/Obj_Snowball/z_obj_snowball.h"

extern "C" {

#ifdef NON_MATCHING
// About 11 words off: the game calls the table's function without a branch (0x3406AC).
static void func_80B03FF8(ObjSnowball* self, PlayState* play) {
    s16 rotY = self->actor.home.rot.y;
    ObjSnowballStruct2* sp18 = &D_0068BE7C[rotY];

    if (sp18->unk_04 != NULL) {
        sp18->unk_04(self, play);
    }

    Actor_PlaySfx(&self->actor, NA_SE_EV_SNOWBALL_BROKEN);

    if (rotY == 5) {
        Flags_SetSwitch(play, OBJSNOWBALL_GET_SWITCH_FLAG(&self->actor));
    }
}

void func_80B0457C(ObjSnowball* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        func_80B03FF8(self, play);
        self->unk_20B = 1;
        if (self->unk_20A == 0) {
            FUN_00445010(self, play);
        } else {
            FUN_004454e4(self, play);
        }
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
#endif
}
