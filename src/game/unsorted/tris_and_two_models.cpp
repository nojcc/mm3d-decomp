/* armcc 5.04 b82 matched TU. */
/* FUN_003b2df8 (0x3B2DF8): destroys the tris collider at +0x1F8 and frees the models at +0x460 and +0x464. Written from
 * the game's code. */
#include "global.h"

typedef struct Unk3B2DF8 {
    /* 0x0 */ char unk_0[0x1F8];
    /* 0x1F8 */ ColliderTris collider;
    /* 0x218 */ char unk_218[0x248];
    /* 0x460 */ void* models[2];
} Unk3B2DF8;

extern "C" {

s32 Collider_DestroyTris(PlayState* play, ColliderTris* tris); // 0x34EF28

void FUN_003b2df8(Unk3B2DF8* self, PlayState* play) {
    Collider_DestroyTris(play, &self->collider);
    func_0048E654(&self->models[0]);
    func_0048E654(&self->models[1]);
}
}
