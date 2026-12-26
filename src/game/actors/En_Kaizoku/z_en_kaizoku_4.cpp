/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Kaizoku/z_en_kaizoku.c.
 * EnKaizoku_Block, with EnKaizoku_SetupSlash inlined. Function bodies as mm's but for `this`, which is
 * `self` in C++ as in zeldaret/oot3d. SetupSlash stops the sword sound with AudioSfx_StopByPosAndId. */
#include "game/actors/En_Kaizoku/z_en_kaizoku.h"

extern "C" {

static void EnKaizoku_Block_SetupSlash(EnKaizoku* self) {
    EnKaizoku_ChangeAnim(self, KAIZOKU_ACTION_SLASH);
    self->swordCollider.base.atFlags &= ~AT_BOUNCED;
    self->actor.speed = 0.0f;
    self->spinAttackState = 0;
    AudioSfx_StopByPosAndId(&self->actor.world.pos, 0x100061F);
    self->action = KAIZOKU_ACTION_SLASH;
    self->actionFunc = EnKaizoku_Slash;
}

#ifdef NON_MATCHING
// 31 off, three words short. The game branches around the combatTimer == 0 playSpeed store where this
// predicates it, and has a nop after the first func_800BE184 check and after DodgeRanged.
void EnKaizoku_Block(EnKaizoku* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 angleToPlayer;

    self->animationsDisabled = true;
    if (self->combatTimer == 0) {
        self->skelAnime.unk_3C.playSpeed = 1.0f;
    }
    if (self->lookTimer == 0) {
        self->animationsDisabled = false;
        angleToPlayer = self->actor.yawTowardsPlayer - self->actor.shape.rot.y;
        if ((ABS_ALT(angleToPlayer) <= 0x4000) && (self->actor.xzDistToPlayer < 40.0f) &&
            (fabsf(self->actor.playerHeightRel) < 50.0f)) {
            if (func_800BE184(play, &self->actor, 100.0f, 10000, 0x4000, self->actor.shape.rot.y)) {
                if (player->meleeWeaponAnimation == PLAYER_MWA_JUMPSLASH_START) {
                    self->bodyCollider.base.acFlags &= ~AC_HARD;
                    EnKaizoku_SetupSpinDodge(self, play);
                } else if ((play->gameplayFrames % 2) == 0) {
                    EnKaizoku_SetupBlock(self);
                } else {
                    self->bodyCollider.base.acFlags &= ~AC_HARD;
                    EnKaizoku_SetupRollBack(self);
                }
            } else {
                angleToPlayer = player->actor.shape.rot.y - self->actor.shape.rot.y;
                if (ABS_ALT(angleToPlayer) < 0x4000) {
                    self->bodyCollider.base.acFlags &= ~AC_HARD;
                    EnKaizoku_Block_SetupSlash(self);
                } else {
                    self->bodyCollider.base.acFlags &= ~AC_HARD;
                    EnKaizoku_SetupCircle(self);
                }
            }
        } else {
            self->bodyCollider.base.acFlags &= ~AC_HARD;
            EnKaizoku_SetupCircle(self);
        }
    } else if ((self->combatTimer == 0) &&
               func_800BE184(play, &self->actor, 100.0f, 10000, 0x4000, self->actor.shape.rot.y)) {
        if (player->meleeWeaponAnimation == PLAYER_MWA_JUMPSLASH_START) {
            self->bodyCollider.base.acFlags &= ~AC_HARD;
            EnKaizoku_SetupSpinDodge(self, play);
        } else if (!EnKaizoku_DodgeRanged(self, play)) {
            if (!(play->gameplayFrames & 1)) {
                if ((self->actor.xzDistToPlayer < 100.0f) && (Rand_ZeroOne() > 0.7f)) {
                    self->bodyCollider.base.acFlags &= ~AC_HARD;
                    EnKaizoku_SetupJump(self);
                } else {
                    self->bodyCollider.base.acFlags &= ~AC_HARD;
                    EnKaizoku_SetupRollBack(self);
                }
            } else {
                EnKaizoku_SetupBlock(self);
            }
        } else {
            return;
        }
        self->animationsDisabled = false;
    }
}
#endif
}
