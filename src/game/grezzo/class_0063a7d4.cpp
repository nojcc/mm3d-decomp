/* armcc 5.04 b82 matched TU. */
/* The skeletons' limb callback objects (include/grezzo/class_0063a7d4.h). No assert string names the file, so the
 * name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. The key functions of Unk63BDE4 and Unk63A7B8
 * (slot 0) are defined here, so this file emits their vtables; Unk63A7D4's (slot 0, 0x5BFBA4) is not. Unk63BDE4's three
 * empty slots were FUN_005eba4c, FUN_005eba50 and FUN_005eba54 in src/game/unsorted/empty_and_const.cpp. */
#include "grezzo/class_0063a7d4.h"
#include "z3Dplayer.h"

void Unk63BDE4::vfunc_00(s32 limbIndex, MtxF* mtx, Vec3f* pos) {
}

void Unk63BDE4::vfunc_08(s32 limbIndex, MtxF* mtx) {
}

void Unk63BDE4::vfunc_0C() {
}

#ifdef NON_MATCHING
// 2 words off: the game saves mtx (r2) and loads unk_14 before it saves this; armcc saves this first.
void Unk63A7D4::vfunc_08(s32 limbIndex, MtxF* mtx) {
    if (unk_14 != NULL && unk_1C == 0) {
        unk_14(arg, limbIndex, mtx, actor);
    }
    if (unk_18 != NULL) {
        unk_18(arg, limbIndex, mtx, actor);
    }
}
#endif

void Unk63A7B8::vfunc_00(s32 limbIndex, MtxF* mtx, Vec3f* pos) {
    Player* player = this->player;

    FUN_001fe8a0(mtx, (MtxF*)player->skelAnime.jointTable[limbIndex].mtx);
    if (unk_10 != NULL) {
        unk_10(arg, limbIndex, mtx, &player->actor);
    }
}

#ifdef NON_MATCHING
// compiler: struct-vfp (17 words off): the game stores the Vec3f with one vstmia; armcc moves it through a core
// register.
void Unk63A7B8::vfunc_08(s32 limbIndex, MtxF* mtx) {
    Player* player = this->player;
    Vec3f pos;

    pos.x = mtx->mf[0][3];
    pos.y = mtx->mf[1][3];
    pos.z = mtx->mf[2][3];
    if (limbIndex != -1) {
        s32 bodyPart = D_0068EE68[player->unk_12051][limbIndex];

        if (bodyPart != -1) {
            player->bodyPartsPos[bodyPart] = pos;
        }
    }
    if (unk_18 != NULL) {
        unk_18(arg, limbIndex, mtx, &player->actor);
    }
}
#endif
