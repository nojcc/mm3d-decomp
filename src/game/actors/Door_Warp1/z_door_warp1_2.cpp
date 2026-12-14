/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Door_Warp1/z_door_warp1.c. DoorWarp1_GetRemains, in its own file so the callers in
 * z_door_warp1.cpp do not inline it. `this` is `self`. */
#include "game/actors/Door_Warp1/z_door_warp1.h"

extern "C" {

s32 DoorWarp1_GetRemains(DoorWarp1* self, PlayState* play) {
    s32 remains = DOORWARP1_REMAINS_NONE;

    if ((play->sceneNum == SCENE_MITURIN_BS) && !CHECK_QUEST_ITEM(QUEST_REMAINS_ODOLWA)) {
        remains = DOORWARP1_REMAINS_ODOLWA;
    } else if ((play->sceneNum == SCENE_HAKUGIN_BS) && !CHECK_QUEST_ITEM(QUEST_REMAINS_GOHT)) {
        remains = DOORWARP1_REMAINS_GOHT;
    } else if ((play->sceneNum == SCENE_SEA_BS) && !CHECK_QUEST_ITEM(QUEST_REMAINS_GYORG)) {
        remains = DOORWARP1_REMAINS_GYORG;
    } else if ((play->sceneNum == SCENE_INISIE_BS) && !CHECK_QUEST_ITEM(QUEST_REMAINS_TWINMOLD)) {
        remains = DOORWARP1_REMAINS_TWINMOLD;
    }
    return remains;
}
}
