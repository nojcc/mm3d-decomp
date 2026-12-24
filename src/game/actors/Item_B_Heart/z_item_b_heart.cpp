/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Item_B_Heart/z_item_b_heart.c. Function body as mm's but for `this`, which is `self` in C++
 * as in zeldaret/oot3d, and MM3D's last line, which stores func_003B9C2C's model of thisx. sInitChain is placed at its
 * address (symbols/data.csv). ItemBHeart_UpdateModel turns the heart 0x2AB a frame, 2/3 of mm's 0x400 (NON_MATCHING).
 */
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
    self->model = func_003B9C2C(thisx, play, 1, 1);
}
#ifdef NON_MATCHING
// 3 words off: the scales' address for the VLDM goes to r0 in the game, r1 here.
static void ItemBHeart_UpdateModel(ItemBHeart* self, PlayState* play) {
    self->actor.shape.rot.y += 0x2AB;
    Math_ApproachF(&self->variableScale, 0.4f, 0.1f, 0.01f);
    Actor_SetScale(&self->actor, self->variableScale * self->baseScale);
}

void ItemBHeart_Update(Actor* thisx, PlayState* play) {
    ItemBHeart* self = (ItemBHeart*)thisx;

    ItemBHeart_UpdateModel(self, play);

    if (!(self->baseScale < BHEART_SCALE_MIN_COLLECTIBLE)) {
        if (Actor_HasParent(&self->actor, play)) {
            Flags_SetCollectible(play, 0x1F);
            Actor_Kill(&self->actor);
            return;
        }
        Actor_OfferGetItem(&self->actor, play, GI_HEART_CONTAINER, 30.0f, 80.0f);
    }
}
#endif

// 0x464848, mm's ItemBHeart_Destroy by the destroy slot of the actor's profile (0x688584); mm's is empty, MM3D's frees
// the model.
void FUN_00464848(Actor* thisx, PlayState* play) {
    ItemBHeart* self = (ItemBHeart*)thisx;

    func_0048E654(&self->model);
}
}
