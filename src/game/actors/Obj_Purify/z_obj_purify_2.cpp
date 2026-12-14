/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Purify/z_obj_purify.c.
 * func_80A85010. Its own unit: ObjPurify_IsPurified is static in z_obj_purify.cpp. `this` is `self`.
 * The purify wait is 45 frames (mm's 30, scaled by 3 / 2). */
#include "game/actors/Obj_Purify/z_obj_purify.h"

extern "C" {

static s32 ObjPurify_IsPurified(ObjPurify* self) {
    ObjPurifyInfo* info = &sObjPurifyInfo[OBJPURIFY_GET_INFO_INDEX(&self->dyna.actor)];

    if (!info->isDekuCity) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_12_01)) {
            return true;
        }
    } else {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_WOODFALL_TEMPLE)) {
            return true;
        }
    }
    return false;
}

static void func_80A85048(ObjPurify* self) {
    self->dyna.actor.draw = func_80A851C8;
    self->gfxIndex = 0;
    self->actionFunc = func_80A85074;
    self->timer = 45;
}

void func_80A85010(ObjPurify* self, PlayState* play) {
    if (ObjPurify_IsPurified(self)) {
        func_80A85048(self);
    }
}
}
