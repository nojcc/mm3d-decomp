/* armcc 5.04 b82. FUN_004e15a8 is NON_MATCHING: see the comment on it. */
/* FUN_004e15a8 (0x4E15A8): scales the actor and its cylinder with the giant's mode and runs its action. Written from
 * the game's code. */
#include "game/actors/Boss_02/z_boss_02.h"

struct Unk4E15A8;
typedef void (*Unk4E15A8Func)(Unk4E15A8* self, PlayState* play);

struct Unk4E15A8 {
    Actor actor;
    ColliderCylinder collider;
    Unk4E15A8Func actionFunc;
    char p[0x25C - 0x254];
    u8 unk_25C;
};

extern "C" {

#ifdef NON_MATCHING
// 9 words off. It matches with the first test in a helper that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void FUN_004e15a8(Actor* thisx, PlayState* play) {
    Unk4E15A8* self = (Unk4E15A8*)thisx;
    if (play->sTwinmoldBattleHandler->giantsMaskCsState != 0 || FUN_0023d63c(play)) {
        if (self->unk_25C == 0) {
            return;
        }
    }
    Actor_SetScale(thisx, play->sGiantModeScaleFactor * D_0065DA68);
    Collider_UpdateCylinder(thisx, &self->collider);
    self->collider.dim.radius = play->sGiantModeScaleFactor * (D_0065DA68 * 1500.0f);
    self->collider.dim.height = play->sGiantModeScaleFactor * (D_0065DA68 * 2500.0f);
    self->actionFunc(self, play);
}
#endif
}
