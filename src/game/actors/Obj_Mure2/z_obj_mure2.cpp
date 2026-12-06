/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Mure2/z_obj_mure2.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * ObjMure2_ClearChildrenList and ObjMure2_KillChildren are static: MM3D inlines them. */
#include "game/actors/Obj_Mure2/z_obj_mure2.h"

extern "C" {

static void ObjMure2_ClearChildrenList(ObjMure2* self) {
    s32 i;

    for (i = 0; i < sChildCounts[OBJ_MURE2_GET_CHILD_TYPE(&self->actor)]; i++) {
        if (self->actors[i] == NULL) {
            continue;
        }
        if ((((self->spawnFlags >> i) & 1) == 0) && (self->actors[i]->update == NULL)) {
            self->spawnFlags |= (1 << i);
            self->actors[i] = NULL;
        }
    }
}

static void ObjMure2_KillChildren(ObjMure2* self, PlayState* play) {
    s32 i;

    for (i = 0; i < sChildCounts[OBJ_MURE2_GET_CHILD_TYPE(&self->actor)]; i++) {
        if (((self->spawnFlags >> i) & 1) == 0) {
            if (self->actors[i] != NULL) {
                if (Actor_HasParent(self->actors[i], play)) {
                    self->spawnFlags |= 1 << i;
                } else {
                    Actor_Kill(self->actors[i]);
                }
                self->actors[i] = NULL;
            }
        } else {
            self->actors[i] = NULL;
        }
    }
}

void ObjMure2_WaitForPlayerOutOfRange(ObjMure2* self, PlayState* play) {
    ObjMure2_ClearChildrenList(self);

    if ((sDeactivationRangesSq[OBJ_MURE2_GET_CHILD_TYPE(&self->actor)] * self->rangeMultiplier) <=
        Math3D_Dist1DSq(self->actor.projectedPos.x, self->actor.projectedPos.z)) {
        self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        ObjMure2_KillChildren(self, play);
        ObjMure2_SetupWaitForPlayerInRange(self);
    }
}

void ObjMure2_Update(Actor* thisx, PlayState* play) {
    ObjMure2* self = (ObjMure2*)thisx;

    if (play->csCtx.state == CS_STATE_IDLE) {
        self->rangeMultiplier = 1.0f;
    } else {
        self->rangeMultiplier = 4.0f;
    }
    self->actionFunc(self, play);
}
}
