/* armcc 5.04 b82. */
/* FUN_004834d4 (0x4834D4): as mm's EnWarpUzu_Update, with the culling distance set to 1000 first: runs its action
 * and sets its collider for the object checks. Written from the game's code. */
#include "global.h"

struct Unk4834D4;

typedef void (*Unk4834D4ActionFunc)(struct Unk4834D4* self, PlayState* play);

typedef struct Unk4834D4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Unk4834D4ActionFunc actionFunc;
    /* 0x1FC */ ColliderCylinder collider;
} Unk4834D4;

extern "C" {

#ifdef NON_MATCHING
// 2 words off: the game saves self before play, this the reverse.
void FUN_004834d4(Actor* thisx, PlayState* play) {
    Unk4834D4* self = (Unk4834D4*)thisx;

    self->actor.cullingVolumeDistance = 1000.0f;
    self->actionFunc(self, play);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}
#endif
}
