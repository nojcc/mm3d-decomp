/* armcc 5.04 b82 matched TU. */
/* From zeldaret/oot3d, src/game/actors/Item_B_Heart/z_item_b_heart.cpp.
 * FUN_00508664 (oot3d's ItemBHeart_Draw) in its own unit. The draw sets the model's matrix and tails to
 * FUN_0020a898 with 0; oot3d makes three virtual calls, the last two with 1. Named FUN_ because that draw
 * shape is shared. */
#include "game/actors/Item_B_Heart/z_item_b_heart.h"

extern "C" {

void FUN_00508664(Actor* thisx, PlayState* play) {
    ItemBHeart* self = (ItemBHeart*)thisx;

    FUN_001fe898(self->model, &self->actor.modelMtx);
    FUN_0020a898(self->model, 0);
}
}
