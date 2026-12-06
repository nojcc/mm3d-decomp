/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Item_B_Heart/z_item_b_heart.c. Function body as mm's but for `this`, which is `self` in C++
 * as in zeldaret/oot3d, and MM3D's last line, which stores func_003B9C2C's model of thisx. sInitChain is placed at its
 * address (symbols/data.csv). */
#include "game/actors/Item_B_Heart/z_item_b_heart.h"

extern "C" {

static InitChainEntry sInitChain[] = {
    ICHAIN_VEC3F_DIV1000(scale, 0, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDistance, 4000, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeScale, 800, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDownward, 800, ICHAIN_STOP),
};

void ItemBHeart_Init(Actor* thisx, PlayState* play) {
    ItemBHeart* self = (ItemBHeart*)thisx;

    if (Flags_GetCollectible(play, 0x1F)) {
        Actor_Kill(&self->actor);
        return;
    }
    Actor_ProcessInitChain(&self->actor, sInitChain);
    ActorShape_Init(&self->actor.shape, 0.0f, NULL, 0.8f);
    if (self->actor.params == BHEART_PARAM_SMALL) {
        self->baseScale = BHEART_SCALE_SMALL;
    } else {
        self->baseScale = BHEART_SCALE_NORMAL;
    }
    self->actor.world.pos.y += 20.0f * self->baseScale;
    self->unk_220 = func_003B9C2C(thisx, play, 1, 1);
}
}
