/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Gakufu/z_en_gakufu.c.
 * EnGakufu_PlayRewardCutscene, with EnGakufu_GiveReward inlined. `this` is `self`. MM3D's: the drops' position is a
 * static with a constructor (0x259E94), CutsceneManager_IsNext takes 0 (0x259E5C) and CutsceneManager_Queue takes 1
 * (0x259F88). */
#include "game/actors/En_Gakufu/z_en_gakufu.h"

extern "C" {

#ifdef NON_MATCHING
// 84 words off: the game reaches both tables from the position's guard (0x259E34, 0x259E3C), so its file defines them
// next to it, with mm's sOcarinaBtnWallYOffsets between. The position's three floats are stored in two steps
// (0x259EAC).
extern u8 sRewardDropsIndex[]; // 0x676370
extern u8 sRewardDrops[];      // 0x676388

static void EnGakufu_GiveReward(EnGakufu* self, PlayState* play) {
    static Vec3fCtor sRewardDropsSpawnTerminaFieldPos(-710.0f, -123.0f, -3528.0f);
    s32 hour;
    s32 i;

    Audio_PlaySfx(NA_SE_SY_CORRECT_CHIME);

    hour = TIME_TO_HOURS_F(CURRENT_TIME);
    for (i = 0; i < 3; i++) {
        Item_DropCollectible(play, &sRewardDropsSpawnTerminaFieldPos, sRewardDrops[i + sRewardDropsIndex[hour]]);
    }

    self->actionFunc = FUN_00580ac8;
}

void EnGakufu_PlayRewardCutscene(EnGakufu* self, PlayState* play) {
    if (self->actor.csId == CS_ID_NONE) {
        EnGakufu_GiveReward(self, play);
    } else if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
        EnGakufu_GiveReward(self, play);
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
#endif
}
