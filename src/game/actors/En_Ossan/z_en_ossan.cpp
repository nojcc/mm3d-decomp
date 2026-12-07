/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ossan/z_en_ossan.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
#include "game/actors/En_Ossan/z_en_ossan.h"

extern "C" {

void FUN_002b9ddc(EnOssan* self) {
    s16 decr = self->blinkTimer - 1;

    if (decr != 0) {
        self->blinkTimer = decr;
    } else {
        self->blinkFunc = EnOssan_Blink;
    }
}

void FUN_0036fed4(EnOssan* self, PlayState* play) {
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        self->actionFunc = self->prevActionFunc;
        Message_ContinueTextbox(play, self->items[self->cursorIndex]->actor.textId);
    }
}
#ifdef NON_MATCHING
// 17 words off: the game keeps thisx and this in two registers, and the save data base in r6.
static void EnOssan_CheckValidSpawn(EnOssan* self) {
    switch (gCommonData.save.day) {
        case 1:
        case 2:
            if ((CURRENT_TIME <= CLOCK_TIME(21, 30)) && (CURRENT_TIME > CLOCK_TIME(6, 0))) {
                if (self->actor.params != ENOSSAN_CURIOSITY_SHOP_MAN) {
                    Actor_Kill(&self->actor);
                }
            } else if (self->actor.params == ENOSSAN_CURIOSITY_SHOP_MAN) {
                Actor_Kill(&self->actor);
            }
            break;

        case 3:
            if (self->actor.params == ENOSSAN_CURIOSITY_SHOP_MAN) {
                Actor_Kill(&self->actor);
            }
            if ((CURRENT_TIME > CLOCK_TIME(22, 0)) || (CURRENT_TIME < CLOCK_TIME(6, 0))) {
                if (self->actor.params != ENOSSAN_CURIOSITY_SHOP_MAN) {
                    Actor_Kill(&self->actor);
                }
            }
            break;

        default:
            break;
    }
}

static void EnOssan_SetupAction(EnOssan* self, EnOssanActionFunc action) {
    self->actionFunc = action;
}

void EnOssan_Init(Actor* thisx, PlayState* play) {
    EnOssan* self = (EnOssan*)thisx;
    s16 objectId;

    if ((self->actor.params > ENOSSAN_PART_TIME_WORKER) && (self->actor.params < ENOSSAN_CURIOSITY_SHOP_MAN)) {
        //! @bug: Impossible to reach, && should be an ||
        Actor_Kill(&self->actor);
        return;
    }
    objectId = sEnOssanObjectIds[thisx->params];
    self->objectSlot = Object_GetSlot(&play->objectCtx, objectId);
    if (self->objectSlot < 0) {
        Actor_Kill(thisx);
        return;
    }
    EnOssan_CheckValidSpawn(self);
    Actor_ProcessInitChain(&self->actor, sEnOssanInitChain);
    EnOssan_SetupAction(self, EnOssan_InitShop);
}
#endif
}
