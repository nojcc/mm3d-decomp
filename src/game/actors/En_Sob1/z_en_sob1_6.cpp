/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sob1/z_en_sob1.c.
 * EnSob1_Init is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Sob1/z_en_sob1.h"
#include "z3Dobject.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: each slot is tested with < 0. 1 word off: the init chain gets the other copy of the actor (0x3FFC80).
extern s16 DAT_006838a0[][3];                     // 0x006838A0
extern InitChainEntry DAT_0068382c[];             // 0x0068382C
void FUN_0029a420(EnSob1* self, PlayState* play); // 0x29A420

static void EnSob1_SetupAction(EnSob1* self, EnSob1ActionFunc action) {
    self->actionFunc = action;
}

static s32 EnSob1_GetObjectIndices(EnSob1* self, PlayState* play, s16* objectIds) {
    if (objectIds[1] != OBJECT_ID_MAX) {
        self->unusedObjectSlot = Object_GetSlot(&play->objectCtx, objectIds[1]);
        if (self->unusedObjectSlot < 0) {
            return false;
        }
    } else {
        self->unusedObjectSlot = OBJECT_SLOT_NONE;
    }
    if (objectIds[2] != OBJECT_ID_MAX) {
        self->shopkeeperAnimObjectSlot = Object_GetSlot(&play->objectCtx, objectIds[2]);
        if (self->shopkeeperAnimObjectSlot < 0) {
            return false;
        }
    } else {
        self->shopkeeperAnimObjectSlot = OBJECT_SLOT_NONE;
    }
    return true;
}

void EnSob1_Init(Actor* thisx, PlayState* play) {
    EnSob1* self = (EnSob1*)thisx;
    s32 pad;
    s16* objectIds;

    switch (ENSOB1_GET_SHOPTYPE(thisx)) {
        case ZORA_SHOP:
            self->shopType = ZORA_SHOP;
            break;

        case GORON_SHOP:
            if (CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_SNOWHEAD_TEMPLE)) {
                self->shopType = GORON_SHOP_SPRING;
            } else {
                self->shopType = GORON_SHOP;
            }
            break;

        case BOMB_SHOP:
            self->shopType = BOMB_SHOP;
            break;

        default:
            Actor_Kill(thisx);
            return;
    }

    objectIds = DAT_006838a0[self->shopType];
    self->mainObjectSlot = Object_GetSlot(&play->objectCtx, objectIds[0]);
    if (self->mainObjectSlot < 0) {
        Actor_Kill(thisx);
        return;
    }
    if (!EnSob1_GetObjectIndices(self, play, objectIds)) {
        Actor_Kill(thisx);
        return;
    }
    Actor_ProcessInitChain(thisx, DAT_0068382c);
    EnSob1_SetupAction(self, FUN_0029a420);
}
#endif
}
