/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Dm_Tsg/z_dm_tsg.c.
 * FUN_0031b394 is mm's DmTsg_Destroy, the destroy slot of the profile at 0x66A734. mm's is empty; MM3D's passes its
 * 100 models at +0x1FC to FUN_004ff040 (the init at 0x31B21C builds them there). */
#include "game/actors/Dm_Tsg/z_dm_tsg.h"

extern "C" {

void FUN_0031b394(Actor* thisx, PlayState* play) {
    DmTsg* self = (DmTsg*)thisx;

    FUN_004ff040(self, DMTSG_UNK_SIZE, self->unk_1FC);
}
}
