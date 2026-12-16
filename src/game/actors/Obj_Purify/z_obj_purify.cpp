/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Purify/z_obj_purify.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the 70.0f MM3D lowers the
 * cursed part by (90.0f in mm); func_80A8515C, ObjPurify_IsPurified and func_80A84EAC are static here because MM3D
 * inlines them, as is func_80A850B0 (into func_80A85074, NON_MATCHING), and Init clears four words mm does not have.
 * sObjPurifyInfo is placed at its address (symbols/data.csv). func_80A851C8 (the draw) draws MM3D's models (unk_214, by
 * gfxIndex: the opaque one, then the translucent one two words on) at the actor's modelMtx (FUN_001fe898, FUN_0020a898)
 * in place of mm's display lists. */
#include "game/actors/Obj_Purify/z_obj_purify.h"

extern "C" {

#ifdef NON_MATCHING
// 23 words off, one word short.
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

static void func_80A84EAC(ObjPurify* self) {
    self->actionFunc = func_80A84EC0;
}

void ObjPurify_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    ObjPurify* self = (ObjPurify*)thisx;
    ObjPurifyInfo* info = &sObjPurifyInfo[OBJPURIFY_GET_INFO_INDEX(&self->dyna.actor)];
    s32 sp20 = OBJPURIFY_GET_UNK_FLAG(thisx);

    Actor_SetScale(&self->dyna.actor, info->scale);
    self->unk_214[0] = 0;
    self->unk_214[1] = 0;
    self->unk_214[2] = 0;
    self->unk_214[3] = 0;
    if (sp20 == 1) {
        DynaPolyActor_Init(&self->dyna, 0);
    }
    self->objectSlot = Object_GetSlot(&play->objectCtx, info->objectId);
    if (self->objectSlot <= OBJECT_SLOT_NONE) {
        Actor_Kill(&self->dyna.actor);
    } else if (sp20 == 0) {
        func_80A84EAC(self);
    } else if (ObjPurify_IsPurified(self)) {
        Actor_Kill(&self->dyna.actor);
    } else {
        func_80A84EAC(self);
    }
}
#endif

static void func_80A8515C(ObjPurify* self) {
    self->dyna.actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->dyna.actor.draw = func_80A851C8;
    self->gfxIndex = 1;
    self->actionFunc = ObjPurify_DoNothing;
}

void func_80A850E8(ObjPurify* self, PlayState* play) {
    Math_StepToF(&self->unk168[0], self->dyna.actor.home.pos.y - 70.0f, 0.9f);
    if (Math_StepToF(&self->unk168[1], self->dyna.actor.home.pos.y, 0.9f)) {
        func_80A8515C(self);
    }
}

#ifdef NON_MATCHING
// armcc swaps r1 and r2 for the timer's base and value, and stores both unk168 floats with one vstmia where the
// game moves yPos to r1 and stores unk168[0] with str.
static void func_80A850B0(ObjPurify* self) {
    f32 yPos = self->dyna.actor.home.pos.y;
    self->dyna.actor.draw = func_80A85304;
    self->unk168[1] = yPos - 70.0f;
    self->actionFunc = func_80A850E8;
    self->unk168[0] = yPos;
}

void func_80A85074(ObjPurify* self, PlayState* play) {
    self->timer--;
    if (self->timer <= 0) {
        func_80A850B0(self);
    }
}
#endif

void func_80A851C8(Actor* thisx, PlayState* play) {
    ObjPurify* self = (ObjPurify*)thisx;

    if (self->unk_214[self->gfxIndex] != NULL) {
        FUN_001fe898(self->unk_214[self->gfxIndex], &thisx->modelMtx);
        FUN_0020a898(self->unk_214[self->gfxIndex], 0);
    }
    if (self->unk_214[self->gfxIndex + 2] != NULL) {
        FUN_001fe898(self->unk_214[self->gfxIndex + 2], &thisx->modelMtx);
        FUN_0020a898(self->unk_214[self->gfxIndex + 2], 0);
    }
}
}
