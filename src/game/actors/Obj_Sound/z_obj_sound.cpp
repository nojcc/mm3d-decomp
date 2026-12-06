/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Sound/z_obj_sound.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the parameter, which is
 * declared as the ObjSound it is rather than cast from Actor. */
#include "game/actors/Obj_Sound/z_obj_sound.h"

extern "C" {

void ObjSound_Destroy(ObjSound* self, PlayState* play) {
    if (self->soundType == OBJ_SOUND_TYPE_BGM) {
        Audio_PlayObjSoundBgm(NULL, NA_BGM_GENERAL_SFX);
    }
}
}
