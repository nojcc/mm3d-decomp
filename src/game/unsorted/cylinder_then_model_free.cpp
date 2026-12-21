/* armcc 5.04 b82 matched TU. */
/* Destroys a cylinder at +0x1FC, then frees the model at +0x1F8 through FUN_004d196c.
 * The list pairs 0x3B3CD8 with oot3d's BgHidanFirewall_Destroy; that actor's copies are
 * FUN_003262d8 and FUN_003d56a4, which free the model at +0x254. FUN_003c9a6c, the destroy of the actor whose
 * ActorInit is at 0x670704 (id 0x22, 0x258 bytes; the list pairs it with BgHidanFirewall_Destroy too), destroys the
 * cylinder at +0x1FC and frees the model at +0x254. No assert string names this file. */
#include "global.h"

// The actor whose ActorInit is at 0x670704, as far as its destroy reads it.
struct Unk3C9A6C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ void* actionFunc; // its init sets it
    /* 0x1FC */ ColliderCylinder collider;
    /* 0x254 */ void* model;
};

extern "C" {

void FUN_003b3cd8(char* self, PlayState* play) {
    Collider_DestroyCylinder(play, (ColliderCylinder*)(self + 0x1FC));
    FUN_004d196c(self, self + 0x1F8, NULL);
}

void FUN_003c9a6c(Actor* thisx, PlayState* play) {
    Unk3C9A6C* self = (Unk3C9A6C*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_004d196c(self, &self->model, NULL);
}
}
