/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Knight/z_en_knight.c.
 * EnKnight_IgosReactToCurtains and EnKnight_KnightCaptainsHatCS, as mm's but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d. The first has EnKnight_SetupIgosSitting inlined (0x27CD2C); its animations are indices from the set
 * unk_10C4 chooses (0x27CC94, 0x27CCE0, 0x27CD30), its timer is 3 where mm's is 2 (0x27CCB8), and its sounds stand
 * where mm has NA_SE_EN_BOSU_STAND, NA_SE_EN_BOSU_SHOCK and NA_SE_EN_BOSU_SHIT (0x27CD78 to 0x27CD80): each id is one
 * more than mm's plus the enemy bank's offset, so they are written as numbers. The second stores the speed first
 * (0x2C6238), keeps its matrix on the stack (0x2C6294) and reads sIgosInstance and sThinKnightInstance from PlayState
 * (0x2C6250, 0x2C6260). */
#include "game/actors/En_Knight/z_en_knight.h"
#include "z3Dmath.h"
#include "z3Dregs.h"

extern "C" {

static void EnKnight_SetupIgosSitting(EnKnight* self, PlayState* play) {
    s32 anim = 77;

    if (self->unk_10C4) {
        anim = 22;
    }
    FUN_00515538(&self->skelAnime, (struct AnimationHeader*)anim, -5.0f);
    self->actionFunc = FUN_002c4c88;
    self->subAction = KNIGHT_SUB_ACTION_IGOS_SITTING_0;
}

void EnKnight_IgosReactToCurtains(EnKnight* self, PlayState* play) {
    self->inCurtainReaction = true;

    if (self->subAction != KNIGHT_SUB_ACTION_CURTAIN_REACT_WAIT) {
        FUN_004cfab0(&self->skelAnime);
    }

    switch (self->subAction) {
        case KNIGHT_SUB_ACTION_CURTAIN_REACT_WAIT:
            break;

        case KNIGHT_SUB_ACTION_CURTAIN_REACT_BEGIN:
            if (self->igosCurtainReaction == 0) {
                s32 anim = 56;

                if (self->unk_10C4) {
                    anim = 1;
                }
                FUN_00515538(&self->skelAnime, (struct AnimationHeader*)anim, 0.0f);
            } else {
                s32 anim = 55;

                if (self->unk_10C4) {
                    anim = 0;
                }
                FUN_00515538(&self->skelAnime, (struct AnimationHeader*)anim, 0.0f);
            }

            Actor_PlaySfx(&self->actor, 0x1000693);

            self->igosCurtainReaction = 1 - self->igosCurtainReaction;
            self->subAction = KNIGHT_SUB_ACTION_CURTAIN_REACT_PERFORM;
            self->timers[0] = 3;
        case KNIGHT_SUB_ACTION_CURTAIN_REACT_PERFORM:
            if (self->timers[0] == 1) {
                if (self->igosCurtainReaction == 0) {
                    Actor_PlaySfx(&self->actor, 0x1000697);
                } else {
                    Actor_PlaySfx(&self->actor, 0x1000698);
                }
            }

            if (!self->inCurtainCutscene) {
                EnKnight_SetupIgosSitting(self, play);
                self->skelAnime.unk_3C.curFrame = 25.0f;
            }
            break;
    }

    self->neckYaw = self->neckYawTarget = self->neckRoll = self->neckRollTarget = 0;
}

void EnKnight_KnightCaptainsHatCS(EnKnight* self, PlayState* play) {
    Vec3f offsetFromPlayer;
    Player* player = GET_PLAYER(play);

    FUN_004cfab0(&self->skelAnime);
    self->actor.speed = 0.0f;
    self->neckYawTarget = 0;
    self->actor.shape.rot.y = self->actor.yawTowardsPlayer;
    self->actor.world.rot.y = self->actor.yawTowardsPlayer;

    if (play->sIgosInstance->subAction == KNIGHT_SUB_ACTION_CAPTAINS_HAT_CS_IGOS_SITTING) {
        MtxF mtx;

        if (self == play->sThinKnightInstance) {
            Mtx_RotateYS(&mtx, play->sIgosInstance->actor.shape.rot.y + 0x1400, MTXMODE_NEW);
        } else {
            Mtx_RotateYS(&mtx, play->sIgosInstance->actor.shape.rot.y - 0x1400, MTXMODE_NEW);
        }

        Mtx_MultVecZ(&mtx, (KREG(19) + 350.0f) - 220.0f, &offsetFromPlayer);
        self->actor.world.pos.x = player->actor.world.pos.x + offsetFromPlayer.x;
        self->actor.world.pos.z = player->actor.world.pos.z + offsetFromPlayer.z;
    }

    if (play->sIgosInstance->actionFunc != FUN_002fe488) {
        EnKnight_SetupWait(self, play);
    }
}
}
