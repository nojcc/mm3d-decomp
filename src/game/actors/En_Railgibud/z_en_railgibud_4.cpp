/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Railgibud/z_en_railgibud.c.
 * EnRailgibud_Grab, with EnRailgibud_MoveToIdealGrabPositionAndRotation inlined. `this` is `self`. MM3D's: FUN_004d06c0
 * is called first (0x400EEC); the angle steps first (0x400F78), and the distance behind the player falls by 3 to 25
 * (0x400F88 to 0x400FAC); the timers are 30 and 60 (mm's 20 and 40), actionVar2 is 151 (0x401180; mm's 100), and the
 * rumble is left out (the nop at 0x4011C8). */
#include "game/actors/En_Railgibud/z_en_railgibud.h"

extern "C" {

#ifdef NON_MATCHING
// About 47 words off: the game keeps the address of the skeleton's frame data in a register (0x400F08).
static s32 EnRailgibud_MoveToIdealGrabPositionAndRotation(EnRailgibud* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    f32 distanceFromTargetYOffset = 0.0f;
    s16 distanceFromTargetAngle;

    distanceFromTargetAngle = Math_SmoothStepToS(&self->actor.shape.rot.y, player->actor.shape.rot.y, 1, 0x1770, 0x64);
    self->actor.world.rot.y = self->actor.shape.rot.y;

    self->unk_AB8 -= 3.0f;
    self->unk_AB8 = (self->unk_AB8 > 25.0f) ? self->unk_AB8 : 25.0f;
    self->actor.world.pos.x = player->actor.world.pos.x - (self->unk_AB8 * Math_SinS(self->actor.world.rot.y));
    self->actor.world.pos.z = player->actor.world.pos.z - (self->unk_AB8 * Math_CosS(self->actor.world.rot.y));
    Math_SmoothStepToF(&self->actor.world.pos.y, player->actor.world.pos.y, 1.0f, 10.0f, 0.0f);

    if (GET_PLAYER_FORM == PLAYER_FORM_HUMAN) {
        distanceFromTargetYOffset = Math_SmoothStepToF(&self->actor.shape.yOffset, -1500.0f, 1.0f, 550.0f, 0.0f);
    }

    if ((ABS(self->unk_AB8) <= 25.1f) && (ABS_ALT(distanceFromTargetAngle) < 100) &&
        (ABS(distanceFromTargetYOffset) <= 1.0f)) {
        return true;
    }

    return false;
}

void EnRailgibud_Grab(EnRailgibud* self, PlayState* play) {
    Actor* playerActor = &GET_PLAYER(play)->actor;
    Player* player = (Player*)playerActor;

    FUN_004d06c0(play);

    switch (self->grabState) {
        case EN_RAILGIBUD_GRAB_START:
            self->unk_AB4 = EnRailgibud_MoveToIdealGrabPositionAndRotation(self, play);
            if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f) &&
                (self->unk_AB4 == true)) {
                self->grabState = EN_RAILGIBUD_GRAB_ATTACK;
                self->skelAnime.unk_89 = 1;
                Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnRailgibudAnimationInfo,
                                             EN_RAILGIBUD_ANIM_GRAB_ATTACK);
            } else if (!(player->stateFlags2 & PLAYER_STATE2_80)) {
                self->skelAnime.unk_89 = 0;
                Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnRailgibudAnimationInfo, EN_RAILGIBUD_ANIM_GRAB_END);
                self->actor.flags |= 1;
                self->grabState = EN_RAILGIBUD_GRAB_RELEASE;
                self->grabDamageTimer = 0;
            }
            break;

        case EN_RAILGIBUD_GRAB_ATTACK:
            if (self->grabDamageTimer == 30) {
                u32 damageSfxId = player->ageProperties->voiceSfxIdOffset + NA_SE_VO_LI_DAMAGE_S;

                play->damagePlayer(play, -8);
                Player_PlaySfx(player, damageSfxId);
                self->grabDamageTimer = 0;
            } else {
                self->grabDamageTimer++;
            }

            if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3.0f)) {
                Actor_PlaySfx(&self->actor, 0x1000550);
            }

            if (!(player->stateFlags2 & PLAYER_STATE2_80) || (player->unk_B62 != 0)) {
                if ((player->unk_B62 != 0) && (player->stateFlags2 & PLAYER_STATE2_80)) {
                    player->stateFlags2 &= ~PLAYER_STATE2_80;
                    player->av2.actionVar2 = 151;
                }

                self->skelAnime.unk_89 = 0;
                Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnRailgibudAnimationInfo, EN_RAILGIBUD_ANIM_GRAB_END);
                self->actor.flags |= 1;
                self->grabState = EN_RAILGIBUD_GRAB_RELEASE;
                self->grabDamageTimer = 0;
            }
            break;

        case EN_RAILGIBUD_GRAB_RELEASE:
            if (FUN_004cfac0(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
                self->grabWaitTimer = 60;
                self->actor.shape.yOffset = 0.0f;
                EnRailgibud_SetupWalkToPlayer(self);
            } else {
                Math_SmoothStepToF(&self->actor.shape.yOffset, 0.0f, 1.0f, 400.0f, 0.0f);
            }
            break;

        default:
            break;
    }
}
#endif
}
