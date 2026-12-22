/* armcc 5.04 b82 matched TU. */
/* FUN_003334a0 (0x3334A0): updates the spheres collider at +0xA48 of its fourth argument for the limb, with the matrix
 * its third points to. Written from the game's code. */
#include "global.h"

typedef struct Unk3334A0 {
    /* 0x000 */ char unk_000[0xA48];
    /* 0xA48 */ ColliderJntSph collider;
} Unk3334A0;

extern "C" {

void FUN_003334a0(PlayState* play, s32 limbIndex, MtxF* mtx, Unk3334A0* self) {
    Collider_UpdateSpheres(limbIndex, &self->collider, mtx);
}
}
