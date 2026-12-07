/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Door_Warp1/z_door_warp1.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits: after each
 * play->transitionType = TRANS_TYPE_FADE_WHITE it also clears play->unk_C535 (as DmTag does), and the test before
 * setting WEEKEVENTREG_ENTERED_WOODFALL_TEMPLE_PRISON is `phi_v0_2 >= 1` (mm's `> 0` gives a strbgt and other
 * registers, 53 words off). Entrances are written as numbers, mm's ENTRANCE() in a comment. */
#include "game/actors/Door_Warp1/z_door_warp1.h"

extern "C" {

void func_808BA10C(DoorWarp1* self, PlayState* play) {
    s32 phi_v0_2;
    u8 phi_a0;
    s32 phi_v0_3;

    if ((play->sceneNum == SCENE_MITURIN_BS) || (play->sceneNum == SCENE_HAKUGIN_BS) ||
        (play->sceneNum == SCENE_INISIE_BS) || (play->sceneNum == SCENE_SEA_BS)) {
        gDungeonBossWarpSceneId = play->sceneNum;
        if (play->sceneNum == SCENE_MITURIN_BS) {
            phi_v0_2 = 0;
        } else if (play->sceneNum == SCENE_HAKUGIN_BS) {
            phi_v0_2 = 1;
        } else if (play->sceneNum == SCENE_INISIE_BS) {
            phi_v0_2 = 2;
        } else if (play->sceneNum == SCENE_SEA_BS) {
            phi_v0_2 = 3;
        } else {
            phi_v0_2 = 0;
        }

        if (self->unk_202 != 0) {
            if (phi_v0_2 >= 1) {
                SET_WEEKEVENTREG(WEEKEVENTREG_ENTERED_WOODFALL_TEMPLE_PRISON);
            }

            switch (phi_v0_2) {
                case 0:
                    phi_a0 = gCommonData.save.unk_EA8[0] & 0xFF;
                    break;

                case 1:
                    phi_a0 = (gCommonData.save.unk_EA8[0] & 0xFF00) >> 8;
                    break;

                case 2:
                    phi_a0 = (gCommonData.save.unk_EA8[0] & 0xFF0000) >> 0x10;
                    break;

                case 3:
                    phi_a0 = (gCommonData.save.unk_EA8[0] & 0xFF000000) >> 0x18;
                    break;

                default:
                    phi_a0 = 0;
                    break;
            }

            switch (phi_a0) {
                case 0:
                    phi_v0_3 = 10;
                    break;

                case 1:
                    phi_v0_3 = 0;
                    break;

                case 2:
                    phi_v0_3 = 1;
                    break;

                case 3:
                    phi_v0_3 = 2;
                    break;

                default:
                    phi_v0_3 = 10;
                    break;
            }

            play->nextEntrance = 0xCC00; // ENTRANCE(GIANTS_CHAMBER, 0)
            if (phi_v0_3 < 10) {
                gCommonData.nextCutsceneIndex = phi_v0_3 + 0xFFF0;
            }

            play->transitionTrigger = TRANS_TRIGGER_START;
            play->transitionType = TRANS_TYPE_FADE_WHITE;
            play->unk_C535 = 0;
            gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
        } else {
            switch (phi_v0_2) {
                case 0:
                    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_WOODFALL_TEMPLE)) {
                        SET_WEEKEVENTREG(WEEKEVENTREG_ENTERED_WOODFALL_TEMPLE_PRISON);
                        play->nextEntrance = 0x3010; // ENTRANCE(WOODFALL_TEMPLE, 1)
                        play->transitionTrigger = TRANS_TRIGGER_START;
                        play->transitionType = TRANS_TYPE_FADE_WHITE;
                        play->unk_C535 = 0;
                        gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
                    } else {
                        play->nextEntrance = 0x8600; // ENTRANCE(WOODFALL, 0)
                        gCommonData.nextCutsceneIndex = 0xFFF0;
                        play->transitionTrigger = TRANS_TRIGGER_START;
                        play->transitionType = TRANS_TYPE_FADE_WHITE;
                        play->unk_C535 = 0;
                        gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
                    }
                    break;

                case 1:
                    SET_WEEKEVENTREG(WEEKEVENTREG_CLEARED_SNOWHEAD_TEMPLE);
                    play->nextEntrance = 0xAE70; // ENTRANCE(MOUNTAIN_VILLAGE_SPRING, 7)
                    play->transitionTrigger = TRANS_TRIGGER_START;
                    play->transitionType = TRANS_TYPE_FADE_WHITE;
                    play->unk_C535 = 0;
                    gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
                    break;

                case 3:
                    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_GREAT_BAY_TEMPLE)) {
                        play->nextEntrance = 0x6A90; // ENTRANCE(ZORA_CAPE, 9)
                        gCommonData.nextCutsceneIndex = 0xFFF0;
                        play->transitionTrigger = TRANS_TRIGGER_START;
                        play->transitionType = TRANS_TYPE_FADE_WHITE;
                        play->unk_C535 = 0;
                        gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
                    } else {
                        SET_WEEKEVENTREG(WEEKEVENTREG_CLEARED_GREAT_BAY_TEMPLE);
                        play->nextEntrance = 0x6A80; // ENTRANCE(ZORA_CAPE, 8)
                        gCommonData.nextCutsceneIndex = 0xFFF0;
                        play->transitionTrigger = TRANS_TRIGGER_START;
                        play->transitionType = TRANS_TYPE_FADE_WHITE;
                        play->unk_C535 = 0;
                        gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
                    }
                    break;

                case 2:
                    SET_WEEKEVENTREG(WEEKEVENTREG_CLEARED_STONE_TOWER_TEMPLE);
                    play->nextEntrance = 0x20F0; // ENTRANCE(IKANA_CANYON, 15)
                    gCommonData.nextCutsceneIndex = 0xFFF2;
                    play->transitionTrigger = TRANS_TRIGGER_START;
                    play->transitionType = TRANS_TYPE_FADE_WHITE;
                    play->unk_C535 = 0;
                    gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
                    break;
            }
        }
    } else if (DOORWARP1_GET_FF00_1(&self->dyna.actor) != 0xFF) {
        if (DOORWARP1_GET_FF(&self->dyna.actor) == ENDOORWARP1_FF_6) {
            gCommonData.respawnFlag = -2;
        }
        play->nextEntrance = play->setupExitList[DOORWARP1_GET_FF00_3(&self->dyna.actor)];
        Scene_SetExitFade(play);
        play->transitionTrigger = TRANS_TRIGGER_START;
    } else {
        func_80169FDC(play);
    }
}
}
