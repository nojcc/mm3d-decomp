/* armcc 5.04 b82. */
/* From zeldaret/oot3d, src/game/actors/En_Torch/z_en_torch.cpp. EnTorch_Init.
 * The grotto chest spawner. `actor` is the spawner.
 * MM3D's: the chest item comes from respawn mode 3, and the spawn's last argument is 1.
 * The params are the contents shifted by 5, or 0x5000, or the low five bits of the respawn data. */
#include "global.h"

#define ACTOR_EN_BOX 6

extern "C" {

extern u8 sEnTorchChestContents[];

void EnTorch_Init(Actor* actor, PlayState* play) {
    s8 returnData = gCommonData.respawn[RESPAWN_MODE_UNK_3].data;

    Actor_Spawn(&play->actorCtx, play, ACTOR_EN_BOX, actor->world.pos.x, actor->world.pos.y, actor->world.pos.z, 0,
                actor->shape.rot.y, 0,
                (sEnTorchChestContents[(returnData >> 5) & 7] << 5) | 0x5000 | (returnData & 0x1F), 1);
    Actor_Kill(actor);
}
}
