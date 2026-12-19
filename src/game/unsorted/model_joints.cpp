/* armcc 5.04 b82 matched TU. */
/* FUN_00239320 (0x239320): a joint's matrix in a model's skeleton (Model, include/z3Dactor.h); the player's draw reads
 * joint 17 through it. Written from the game's code: no zeldaret counterpart. No assert string names the file, so the
 * name is a placeholder. */
#include "global.h"
#include "grezzo/anim_player_factories.h"

extern "C" {

MtxF* FUN_00239320(Model* model, s32 jointIndex) {
    return &model->skeleton->jointMtxs[jointIndex];
}
}
