/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_actor.c.
 * Actor_WorldToActorCoords and FaceChange_UpdateBlinking, in their own unit so the one-caller statics
 * in z_actor.cpp stay inlined. The blink interval is FUN_001f7488, the frame-scaled Rand_S16Offset.
 * The half-open face is `timer <= 1`: `timer < 2` compared against 2. */
#include "global.h"

extern "C" {

void Actor_WorldToActorCoords(Actor* actor, Vec3f* offset, Vec3f* point) {
    f32 cos = Math_CosS(actor->shape.rot.y);
    f32 sin = Math_SinS(actor->shape.rot.y);
    f32 diffX;
    f32 diffZ;

    diffX = point->x - actor->world.pos.x;
    diffZ = point->z - actor->world.pos.z;
    offset->x = (diffX * cos) - (diffZ * sin);
    offset->z = (diffZ * cos) + (diffX * sin);
    offset->y = point->y - actor->world.pos.y;
}

// The blink interval is FUN_001f7488, the frame-scaled Rand_S16Offset.
s16 FaceChange_UpdateBlinking(FaceChange* faceChange, s16 blinkIntervalBase, s16 blinkIntervalRandRange,
                              s16 blinkDuration) {
    if (DECR(faceChange->timer) == 0) {
        faceChange->timer = FUN_001f7488(blinkIntervalBase, blinkIntervalRandRange);
    }

    if (faceChange->timer - blinkDuration > 0) {
        faceChange->face = 0;
    } else if ((faceChange->timer - blinkDuration >= -1) || (faceChange->timer <= 1)) {
        faceChange->face = 1;
    } else {
        faceChange->face = 2;
    }

    return faceChange->face;
}
}
