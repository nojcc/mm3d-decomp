/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Makekinsuta/z_obj_makekinsuta.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. func_8099FA40 is static:
 * MM3D inlines it. The chest flag is bits 2-7 of the Skulltula's params where mm's is bits 2-9 (0xFC, not
 * 0x3FC), as MM3D's bytes are. sInitChain is placed at its address (symbols/data.csv). */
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
}
