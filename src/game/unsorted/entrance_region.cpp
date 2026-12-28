/* armcc 5.04 b82 matched TU. */
/* FUN_00595e70 (0x595E70): the region of an entrance's scene, from the table at 0x620760. With a play state,
 * ENTR_SCENE_FAIRY_FOUNTAIN takes its region from the table at 0x620C38 by curSpawn % 5, and ENTR_SCENE_GROTTOS the
 * region of the entrance scene of respawn[RESPAWN_MODE_UNK_3]; when that is entrance scene 0, curSpawn 6, 8, 12, 14
 * or 15 gives ENTR_SCENE_DEKU_PALACE and 16 ENTR_SCENE_GORON_VILLAGE_WINTER instead. Written from the game's code. */
#include "global.h"

extern "C" {

u8 FUN_00595e70(PlayState* play, s32 scene) {
    s32 region = DAT_00620760[scene];

    if (play == NULL) {
        return region;
    }
    if (scene == ENTR_SCENE_FAIRY_FOUNTAIN) {
        region = DAT_00620c38[play->curSpawn % 5];
    } else if (scene == ENTR_SCENE_GROTTOS) {
        s32 entranceScene = gCommonData.respawn[RESPAWN_MODE_UNK_3].entrance >> 9;

        if (entranceScene == 0) {
            switch (play->curSpawn) {
                case 6:
                case 8:
                case 12:
                case 14:
                case 15:
                    entranceScene = ENTR_SCENE_DEKU_PALACE;
                    break;

                case 16:
                    entranceScene = ENTR_SCENE_GORON_VILLAGE_WINTER;
                    break;
            }
        }
        region = DAT_00620760[entranceScene];
    }
    return region;
}
}
