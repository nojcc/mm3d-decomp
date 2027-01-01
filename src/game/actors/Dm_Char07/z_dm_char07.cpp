/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Dm_Char07/z_dm_char07.c: FUN_0041e69c, mm's DmChar07_Update by the update slot of
 * the actor's profile (0x669D10). `this` is `self`.
 * FUN_0041e48c (0x41E48C) is mm's DmChar07_Draw, by the draw slot of the same profile. MM3D draws models in place of
 * mm's display lists, each at a copy of the actor's matrix (0x41E4A0) and only when it has one, in one switch for mm's
 * two (opaque and translucent). */
#include "game/actors/Dm_Char07/z_dm_char07.h"

extern "C" {

void FUN_0041e48c(Actor* thisx, PlayState* play) {
    DmChar07* self = (DmChar07*)thisx;
    Mtx34 mtx(self->dyna.actor.modelMtx);

    switch (self->dyna.actor.params) {
        case DMCHAR07_STAGE:
            if (self->unk_37C != NULL) {
                FUN_001fe898(self->unk_37C, &mtx);
                FUN_0020a898(self->unk_37C, 0);
            }
            break;

        case DMCHAR07_CREDITS_STAGE:
            if (self->unk_380 != NULL) {
                FUN_001fe898(self->unk_380, &mtx);
                FUN_0020a898(self->unk_380, 0);
            }
            if (self->unk_368[0] != NULL) {
                FUN_001fe898(self->unk_368[0], &mtx);
                FUN_0020a898(self->unk_368[0], 0);
            }
            if (self->unk_368[1] != NULL) {
                FUN_001fe898(self->unk_368[1], &mtx);
                FUN_0020a898(self->unk_368[1], 0);
            }
            if (self->unk_368[2] != NULL) {
                FUN_001fe898(self->unk_368[2], &mtx);
                FUN_0020a898(self->unk_368[2], 0);
            }
            if (self->unk_368[3] != NULL) {
                FUN_001fe898(self->unk_368[3], &mtx);
                FUN_0020a898(self->unk_368[3], 0);
            }
            if (self->unk_368[4] != NULL) {
                FUN_001fe898(self->unk_368[4], &mtx);
                FUN_0020a898(self->unk_368[4], 0);
            }
            break;

        case DMCHAR07_SPOTLIGHTS:
            if ((self->spotlightFlags & DMCHAR07_STAGE_RIGHT_SPOTLIGHT) && (self->unk_368[0] != NULL)) {
                FUN_001fe898(self->unk_368[0], &mtx);
                FUN_0020a898(self->unk_368[0], 0);
            }
            if ((self->spotlightFlags & DMCHAR07_UPSTAGE_RIGHT_SPOTLIGHT) && (self->unk_368[1] != NULL)) {
                FUN_001fe898(self->unk_368[1], &mtx);
                FUN_0020a898(self->unk_368[1], 0);
            }
            if ((self->spotlightFlags & DMCHAR07_STAGE_CENTER_SPOTLIGHT) && (self->unk_368[2] != NULL)) {
                FUN_001fe898(self->unk_368[2], &mtx);
                FUN_0020a898(self->unk_368[2], 0);
            }
            if ((self->spotlightFlags & DMCHAR07_UPSTAGE_LEFT_SPOTLIGHT) && (self->unk_368[3] != NULL)) {
                FUN_001fe898(self->unk_368[3], &mtx);
                FUN_0020a898(self->unk_368[3], 0);
            }
            if ((self->spotlightFlags & DMCHAR07_DOWNSTAGE_CENTER_SPOTLIGHT) && (self->unk_368[4] != NULL)) {
                FUN_001fe898(self->unk_368[4], &mtx);
                FUN_0020a898(self->unk_368[4], 0);
            }
            break;

        case DMCHAR07_DISHES:
            if (self->unk_384 != NULL) {
                FUN_001fe898(self->unk_384, &mtx);
                FUN_0020a898(self->unk_384, 0);
            }
            break;

        default:
            break;
    }
}

void FUN_0041e69c(Actor* thisx, PlayState* play) {
    DmChar07* self = (DmChar07*)thisx;

    self->actionFunc(self, play);
}
}
