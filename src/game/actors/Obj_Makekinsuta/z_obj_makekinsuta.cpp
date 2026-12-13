/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Makekinsuta/z_obj_makekinsuta.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. func_8099FA40 is static:
 * MM3D inlines it. The chest flag is bits 2-7 of the Skulltula's params where mm's is bits 2-9 (0xFC, not
 * 0x3FC), as MM3D's bytes are. sInitChain is placed at its address (symbols/data.csv).
 * ObjMakekinsuta_Update queues the cutscene with MM3D's second argument 1, and its idle timer is 12
 * (mm's 8) or FUN_001f7488(0x28, 0x28). ObjMakekinsuta_Destroy (NON_MATCHING) is 2 words off:
 * the game moves play into r0 before it saves play. */
#include "game/actors/Obj_Makekinsuta/z_obj_makekinsuta.h"

extern "C" {

static InitChainEntry sInitChain[] = {
    ICHAIN_F32(cullingVolumeDistance, 1, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeScale, 1, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDownward, 1, ICHAIN_STOP),
};

static bool func_8099FA40(ObjMakekinsuta* self, PlayState* play) {
    s32 chestFlag = -1;
    s32 skulltulaParams = (OBJMAKEKINSUTA_GET_1F(&self->actor) << 2) | 0xFF01;

    if (OBJMAKEKINSUTA_GETS_3(skulltulaParams)) {
        chestFlag = OBJMAKEKINSUTA_GETS_FC(skulltulaParams);
    }
    return (chestFlag < 0) == true || !Flags_GetTreasure(play, chestFlag);
}

void ObjMakekinsuta_Init(Actor* thisx, PlayState* play) {
    ObjMakekinsuta* self = (ObjMakekinsuta*)thisx;

    Actor_ProcessInitChain(&self->actor, sInitChain);
    if (!func_8099FA40(self, play)) {
        self->unk144 = -1;
    }
    if (Flags_GetSwitch(play, OBJMAKEKINSUTA_GET_SWITCH_FLAG(thisx))) {
        Actor_Kill(&self->actor);
    }
}

#ifdef NON_MATCHING
void ObjMakekinsuta_Destroy(Actor* thisx, PlayState* play) {
    ObjMakekinsuta* self = (ObjMakekinsuta*)thisx;

    if (func_8099FA40(self, play)) {
        Flags_UnsetSwitch(play, OBJMAKEKINSUTA_GET_SWITCH_FLAG(thisx));
    }
}
#endif

#define NA_SE_EN_STALGOLD_ROLL 0x1000642

#ifdef NON_MATCHING
// 9 words off, one long. play is saved and restored around the switch-flag load; the game moves play into r0
// first and loads the flag into r1. The timer is 12 (mm's 8) or FUN_001f7488(0x28, 0x28).
void ObjMakekinsuta_Update(Actor* thisx, PlayState* play) {
    ObjMakekinsuta* self = (ObjMakekinsuta*)thisx;

    if (Flags_GetSwitch(play, OBJMAKEKINSUTA_GET_SWITCH_FLAG(thisx))) {
        self->actor.update = func_8099FD7C;
        CutsceneManager_Queue(self->actor.csId, 1);
    } else if (self->unk144 >= 0) {
        if (self->unk144 == 0) {
            Actor_PlaySfx(&self->actor, NA_SE_EN_STALGOLD_ROLL);
            if (Rand_ZeroOne() < 0.1f) {
                self->unk144 = FUN_001f7488(0x28, 0x28);
            } else {
                self->unk144 = 12;
            }
        } else {
            self->unk144--;
        }
    }
}
#endif
}
