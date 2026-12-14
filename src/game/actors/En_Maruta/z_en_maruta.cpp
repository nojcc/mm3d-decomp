/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Maruta/z_en_maruta.c. `this` is `self` in C++ as in zeldaret/oot3d. MM3D's difference:
 * EnMaruta_InPositionWhole is mm's EnMaruta_SittingWhole without its turn toward the player (mm turns the log by
 * 0x2AAA when the player is more than 0x1555 to either side). EnMaruta_StartRetracting is static: MM3D inlines it.
 * EnMaruta_RetractWhole scales the gravity step and the position step by (2.0f / 3.0f).
 * EnMaruta_RetractAfterCut waits 60 frames (mm's 40) and keeps moving while the timer is past 45 (mm's 30);
 * the height test is world.y > floor - 630 (mm tests floor - 630 < world.y).
 */
#include "game/actors/En_Maruta/z_en_maruta.h"
#include "game/actors/En_Kendo_Js/z_en_kendo_js.h"

extern "C" {

void EnMaruta_Flatten(EnMaruta* self, PlayState* play) {
    if (self->actor.scale.y == 0.0f) {
        if (self->actor.scale.x == 0.0f) {
            Actor_Kill(&self->actor);
            return;
        }
        Math_SmoothStepToF(&self->actor.scale.x, 0.0f, 0.2f, 0.01f, 0.001f);
        Math_SmoothStepToF(&self->actor.scale.z, 0.0f, 0.2f, 0.01f, 0.001f);
    } else {
        Math_SmoothStepToF(&self->actor.scale.y, 0.0f, 0.2f, 0.003f, 0.001f);
    }
}

void EnMaruta_WaitToFlatten(EnMaruta* self, PlayState* play) {
    if (self->timer > 150) {
        self->actor.colChkInfo.health = 0;
    } else {
        self->timer++;
    }
}

static void EnMaruta_SetInPositionWhole(EnMaruta* self) {
    self->actionFunc = EnMaruta_InPositionWhole;
}

void EnMaruta_RiseThroughFloor(EnMaruta* self, PlayState* play) {
    if (Math_SmoothStepToF(&self->actor.world.pos.y, self->actor.home.pos.y, 0.4f, 100.0f, 10.0f) == 0.0f) {
        EnMaruta_SetInPositionWhole(self);
    }
}

static void EnMaruta_StartRetracting(EnMaruta* self) {
    self->collider.base.acFlags |= AC_HIT;
    self->actor.velocity.y = 0.0f;
    self->actor.gravity = -2.0f;
    self->actionFunc = EnMaruta_RetractWhole;
}

void EnMaruta_InPositionWhole(EnMaruta* self, PlayState* play) {
    if (self->isRetracting == true) {
        EnMaruta_StartRetracting(self);
    }

    if ((self->actor.parent != NULL) && (self->actor.parent->id == ACTOR_EN_KENDO_JS)) {
        EnKendoJs* kendoJs = (EnKendoJs*)self->actor.parent;

        kendoJs->isPlayerLockedOn = self->actor.isLockedOn;
    }
}

void EnMaruta_RetractWhole(EnMaruta* self, PlayState* play) {
    if ((self->actor.floorHeight - 630.0f) < self->actor.world.pos.y) {
        self->actor.velocity.y += self->actor.gravity * (2.0f / 3.0f);
        self->actor.world.pos.y += self->actor.velocity.y * (2.0f / 3.0f);
    } else {
        if ((self->actor.parent != NULL) && (self->actor.parent->id == ACTOR_EN_KENDO_JS)) {
            EnKendoJs* kendoJs = (EnKendoJs*)self->actor.parent;

            kendoJs->numLogs--;
        }
        Actor_Kill(&self->actor);
    }
}

void EnMaruta_RetractAfterCut(EnMaruta* self, PlayState* play) {
    if (self->timer == 60) {
        Actor_Kill(&self->actor);
        return;
    }

    if ((self->actor.world.pos.y > (self->actor.floorHeight - 630.0f)) && (self->timer > 45)) {
        self->actor.velocity.y += self->actor.gravity * (2.0f / 3.0f);
        self->actor.world.pos.y += self->actor.velocity.y * (2.0f / 3.0f);
    }

    self->timer++;
}
}
