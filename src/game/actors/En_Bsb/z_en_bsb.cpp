/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Bsb/z_en_bsb.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's EnBsb_ChangeAnim,
 * which takes mm's -2.0f morph frames as an argument. func_80C0CB3C inlines func_80C0CCCC (static);
 * func_80C0E9CC compares the cue's id with cueId the other way round. func_80C0D27C thaws at 90 frames where mm
 * thaws at 60 (x3/2). func_80C0D384 tests the animation's end with FUN_0022dc60 where mm compares curFrame with
 * animEndFrame.
 * func_80C0CFDC is mm's body; the function at 0x27154C stores it as actionFunc (0x2716C0). */
#include "game/actors/En_Bsb/z_en_bsb.h"

extern "C" {

static void func_80C0CCCC(EnBsb* self) {
    EnBsb_ChangeAnim(self, ENBSB_ANIM_23, -2.0f);
    self->actionFunc = func_80C0CD04;
}

void func_80C0CB3C(EnBsb* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->actor.velocity.y > 0.0f) {
        Math_ApproachF(&self->actor.world.pos.x, player->actor.world.pos.x, 0.5f, 30.0f);
        Math_ApproachF(&self->actor.world.pos.z, player->actor.world.pos.z, 0.5f, 30.0f);
        return;
    }

    self->actor.gravity = -8.0f;

    if (self->animIndex != ENBSB_ANIM_22) {
        EnBsb_ChangeAnim(self, ENBSB_ANIM_22, -2.0f);
    }

    if ((fabsf(player->actor.world.pos.y - self->actor.world.pos.y) < 40.0f) && (self->actor.xzDistToPlayer < 70.0f) &&
        (player->invincibilityTimer == 0)) {
        func_800B8D50(play, &self->actor, 2.0f, self->actor.yawTowardsPlayer, 5.0f, 16);
    }

    if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        Actor_SpawnFloorDustRing(play, &self->actor, &self->actor.world.pos, self->actor.shape.shadowScale, 10, 8.0f,
                                 2000, 100, true);
        Actor_RequestQuakeAndRumble(&self->actor, play, 10, 10);
        Actor_PlaySfx(&self->actor, NA_SE_EN_EYEGOLE_ATTACK);
        func_80C0CCCC(self);
    }
}

s32 func_80C0E9CC(EnBsb* self, PlayState* play) {
    s32 cueChannel;

    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_532)) {
        cueChannel = Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_532);
        if (play->csCtx.actorCues[cueChannel]->id != self->cueId) {
            if (self->unk_02B4 != 14) {
                func_80C0E178(self);
            }

            switch (play->csCtx.actorCues[cueChannel]->id) {
                case 1:
                    EnBsb_ChangeAnim(self, ENBSB_ANIM_13, -2.0f);
                    break;

                case 2:
                    if ((self->animIndex != ENBSB_ANIM_14) && (self->animIndex != ENBSB_ANIM_15)) {
                        EnBsb_ChangeAnim(self, ENBSB_ANIM_14, -2.0f);
                    }
                    break;

                case 3:
                    if ((self->animIndex != ENBSB_ANIM_16) && (self->animIndex != ENBSB_ANIM_17)) {
                        EnBsb_ChangeAnim(self, ENBSB_ANIM_16, -2.0f);
                    }
                    break;

                case 4:
                    if ((self->animIndex != ENBSB_ANIM_18) && (self->animIndex != ENBSB_ANIM_19)) {
                        EnBsb_ChangeAnim(self, ENBSB_ANIM_18, -2.0f);
                    }
                    break;

                case 5:
                    SET_WEEKEVENTREG(WEEKEVENTREG_23_04);
                    Actor_PlaySfx(&self->actor, NA_SE_EN_KITA_BREAK);
                    break;

                case 6:
                    Flags_SetSwitch(play, self->switchFlag2);
                    Actor_PlaySfx(&self->actor, NA_SE_SY_PIECE_OF_HEART);
                    break;

                default:
                    break;
            }
        }
        self->cueId = play->csCtx.actorCues[cueChannel]->id;
        Cutscene_ActorTranslateAndYaw(&self->actor, play, cueChannel);
        return true;
    }

    return false;
}

void func_80C0CFDC(EnBsb* self, PlayState* play) {
    if (self->unk_0294 == 0) {
        func_80C0C86C(self);
    }
}

void func_80C0D27C(EnBsb* self, PlayState* play) {
    if ((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) && (self->drawDmgEffTimer != 0) &&
        (self->drawDmgEffTimer < 90)) {
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX;
    }

    if (((self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_SFX) ||
         (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX)) &&
        (self->drawDmgEffTimer != 0)) {
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, ENBSB_BODYPART_MAX, 2,
                              self->drawDmgEffFrozenSteamScale, 0.4f);
        self->drawDmgEffTimer = 0;
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
    }

    if (self->unk_0294 == 0) {
        func_80C0C86C(self);
    }
}

void func_80C0D384(EnBsb* self, PlayState* play) {
    if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3.0f)) {
        func_80C0C86C(self);
    }
}
}
