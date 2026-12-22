/* armcc 5.04 b82 matched TU. */
/* FUN_004cf2d0 (0x4CF2D0): releases the object at +0x258 through FUN_00110220's manager when there is one, then
 * destroys the cylinder at +0x1F8. Written from the game's code. */
#include "global.h"

typedef struct Unk4CF2D0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider;
    /* 0x250 */ char unk_250[0x8];
    /* 0x258 */ void* unk_258;
} Unk4CF2D0;

extern "C" {

void FUN_004cf2d0(Unk4CF2D0* self, PlayState* play) {
    if (self->unk_258 != NULL) {
        FUN_005db6dc(FUN_00110220(), self->unk_258);
        self->unk_258 = NULL;
    }
    Collider_DestroyCylinder(play, &self->collider);
}
}
