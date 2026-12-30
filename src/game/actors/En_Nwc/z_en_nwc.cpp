/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Nwc/z_en_nwc.c.
 * `this` is `self`. EnNwc_ToggleState is mm's.
 * EnNwc_LoadNiwSkeleton, with EnNwc_ToggleState inlined. MM3D's:
 * - The skeleton is given the archive of the object's slot (0x25EA9C) in place of mm's two stores to gSegments, and
 *   FUN_004c3b88 makes it without an animation (0x25EAB8), as EnNiw_Init does.
 * - The animation is the index NIW_SKELANIM_IDLE, with -5.0f morph frames (0x25EAF0; mm's 0.0f).
 * - Bit 3 of the actor's byte at 0x20 and unk_724 are set (0x25EB1C, 0x25EB24), which mm does not have. */
#include "game/actors/En_Nwc/z_en_nwc.h"

extern "C" {

void EnNwc_ToggleState(EnNwc* self) {
    self->actor.speed = 0.0f;
    if (self->state != NWC_STATE_CHECK_BREMAN) {
        EnNwc_ChangeState(self, NWC_STATE_CHECK_BREMAN);
    } else {
        EnNwc_ChangeState(self, Rand_ZeroFloat(2.0f) + 1.0f);
    }
}

void EnNwc_LoadNiwSkeleton(EnNwc* self, PlayState* play) {
    if (Object_IsLoaded(&play->objectCtx, self->niwObjectSlot)) {
        ZARInfo* zarInfo = &Object_GetLoadedEntry(play, self->niwObjectSlot)->zarInfo;

        self->niwSkeleton.zarInfo = zarInfo;
        FUN_004c3b88(zarInfo, play, &self->niwSkeleton, ZARInfo_GetCMBByIndex(zarInfo, 0, 1), self->actor.unk_17C,
                     (struct AnimationHeader*)0, self->jointTable, self->morphTable, NIW_LIMB_MAX);
        FUN_0046bf8c(&self->niwSkeleton, NIW_SKELANIM_IDLE, 1.0f, 0.0f,
                     FUN_00240c08(&self->niwSkeleton, NIW_SKELANIM_IDLE), ANIMMODE_LOOP, -5.0f);

        self->actor.unk_020[0] |= 8;
        self->unk_724 = 1;
        self->state = NWC_STATE_NIW_LOADED;
        EnNwc_ToggleState(self);
    }
}
}
