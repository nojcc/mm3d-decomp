/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Dm_Char05/z_dm_char05.c.
 * Function body unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits:
 * func_80AACAE4 gives the Couple's Mask only when the current entrance's scene (entrance >> 9) is not 14, and
 * compares the cue's startFrame with curFrame (mm's compares curFrame with startFrame).
 * FUN_00382698 (mm's func_80AAC990), FUN_0046e2c8 (mm's func_80AACA98), FUN_00491a94 (mm's func_80AACD1C) and
 * FUN_0046e28c (mm's func_80AACE10) test objectSlot >= 0 (0x3826B4, 0x46E2E4, 0x491AB0, 0x46E2A8), mm >
 * OBJECT_SLOT_NONE. FUN_004ad7b0 is MM3D's: the same for OBJECT_GI_SCHEDULE and FUN_004ad7ec. */
#include "game/actors/Dm_Char05/z_dm_char05.h"

extern "C" {

void func_80AACAE4(DmChar05* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_564)) {
        s32 cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_564);

        if (play->csCtx.actorCues[cueChannel]->id == 2) {
            if ((gCommonData.entrance >> 9) != 14 &&
                play->csCtx.actorCues[cueChannel]->startFrame == play->csCtx.curFrame) {
                Item_Give(play, ITEM_MASK_COUPLE);
            }
            self->unk_18E = 1;
            self->unk_190.x = play->csCtx.actorCues[cueChannel]->startPos.x;
            self->unk_190.y = play->csCtx.actorCues[cueChannel]->startPos.y;
            self->unk_190.z = play->csCtx.actorCues[cueChannel]->startPos.z;
        } else {
            self->unk_18E = 0;
        }
    }
}

void FUN_00382698(DmChar05* self, PlayState* play) {
    s32 objectSlot = Object_GetSlot(&play->objectCtx, OBJECT_GI_GOLONMASK);

    if (objectSlot >= 0) {
        self->objectSlot = objectSlot;
        self->actionFunc = FUN_00382754;
    }
}

void FUN_0046e2c8(DmChar05* self, PlayState* play) {
    s32 objectSlot = Object_GetSlot(&play->objectCtx, OBJECT_GI_MASK13);

    if (objectSlot >= 0) {
        self->objectSlot = objectSlot;
        self->actionFunc = func_80AACAE4;
    }
}

void FUN_00491a94(DmChar05* self, PlayState* play) {
    s32 objectSlot = Object_GetSlot(&play->objectCtx, OBJECT_GI_ZORAMASK);

    if (objectSlot >= 0) {
        self->objectSlot = objectSlot;
        self->actionFunc = FUN_004c4cec;
    }
}

void FUN_0046e28c(DmChar05* self, PlayState* play) {
    s32 objectSlot = Object_GetSlot(&play->objectCtx, OBJECT_GI_MASK15);

    if (objectSlot >= 0) {
        self->objectSlot = objectSlot;
        self->actionFunc = FUN_00491a1c;
    }
}

void FUN_004ad7b0(DmChar05* self, PlayState* play) {
    s32 objectSlot = Object_GetSlot(&play->objectCtx, OBJECT_GI_SCHEDULE);

    if (objectSlot >= 0) {
        self->objectSlot = objectSlot;
        self->actionFunc = FUN_004ad7ec;
    }
}
}
