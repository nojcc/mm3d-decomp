/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_player_actor/z_player.c.
 * FUN_00226ed0, mm's Player_Action_15: FUN_00236874 sets it where mm's func_8083AF8C does. `this` is `self`. MM3D's:
 * the footsteps come at frames 6 and 13 (0x226F78 to 0x226FE0), Player_DecelerateToZero is not called, and both exits
 * wait for the end of the animation (0x226FE4). */
#include "global.h"
#include "z3Dregs.h"

extern "C" {

#ifdef NON_MATCHING
// 12 words off: the game leaves the stack for its call of FUN_0022df90 (0x226F9C). It matches with mm's early return
// turned into an else, whose only reason is the generated code, so it is ruled out.
static void func_8083B090(Player* self, PlayState* play) {
    FUN_001d2ec8(play, self, (void*)FUN_00235c3c, 1);
    FUN_00228fcc(&self->skelAnime, play, 53, 6.0f / 3.0f);
    self->skelAnime.unk_89 = 0;
}

void FUN_00226ed0(Player* self, PlayState* play) {
    s32 animFinished = PlayerAnimation_Update(play, &self->skelAnime);
    f32 speedTarget;
    s16 yawTarget;

    if (FUN_001dde28(play, self, D_0068DFF3, true)) {
        return;
    }

    if (!Player_UpdateHostileLockOn(self) && !FUN_0022b62c(self)) {
        FUN_0022df90(self, play);
        return;
    }

    Player_GetMovementSpeedAndYaw(self, &speedTarget, &yawTarget, 0.0f, play);

    if ((self->skelAnime.unk_3C.morphWeight == 0.0f) && (FUN_0022dd30(&self->skelAnime, 5.0f) > 0.0f)) {
        if (FUN_0022dc64(&self->skelAnime, 6.0f, 1.0f) || FUN_0022dc64(&self->skelAnime, 13.0f, 1.0f)) {
            FUN_00235048(self, play, self->speedXZ);
        }

        if (animFinished) {
            if (func_8083E404(self, speedTarget, yawTarget) < 0) {
                FUN_00236874(self, yawTarget, play);
            } else {
                func_8083B090(self, play);
            }
        }
    }
}
#endif

#ifdef NON_MATCHING
// FUN_0023acdc is mm's Player_Action_38. MM3D's: FUN_00231990 starts the next animation (0x23AD48), the buttons are A,
// B, X and Y (0x23AD6C), and bits 0 and 1 of unk_129D0[1] do the same for the player (after 0x23AD78). 4 words off: the
// registers of the pad and of the button mask (0x23AD6C).
static s32 Player_DecelerateToZero(Player* self) {
    return Math_StepToF(&self->speedXZ, 0.0f, R_DECELERATE_RATE / 100.0f);
}

void FUN_0023acdc(Player* self, PlayState* play) {
    Player_DecelerateToZero(self);

    if (PlayerAnimation_Update(play, &self->skelAnime)) {
        FUN_00231990(play, self, -1);
        self->av2.actionVar2 = 1;
    } else if (self->av2.actionVar2 == 0) {
        if (FUN_0022dc64(&self->skelAnime, 27.0f, 1.0f)) {
            Actor* interactRangeActor = self->interactRangeActor;

            self->heldActor = interactRangeActor;
            self->actor.child = interactRangeActor;
            interactRangeActor->parent = &self->actor;
        } else if (FUN_0022dc64(&self->skelAnime, 25.0f, 1.0f)) {
            Player_AnimSfx_PlayVoice(self, 0x10007FA);
        }
    } else if (CHECK_BTN_ANY(self->pad->buttonsPressed, PAD_A | PAD_B | PAD_X | PAD_Y) ||
               ((self->actor.category == ACTORCAT_PLAYER) && (self->unk_129D0[1] & 3))) {
        FUN_001d2ec8(play, self, (void*)FUN_0023d798, 1);
        FUN_0022c284(play, self, -1);
    }
}
#endif
}
