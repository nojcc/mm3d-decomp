/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Tag_Obj/z_en_tag_obj.c. FUN_00402cdc, mm's EnTagObj_Init by the init slot of the
 * actor's profile (0x684EE0). Body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Tag_Obj/z_en_tag_obj.h"

extern "C" {

void FUN_00402cdc(Actor* thisx, PlayState* play) {
    EnTagObj* self = (EnTagObj*)thisx;

    self->hasSpawnedSeahorse = false;
}
}
