/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_Dy_Yoseizo/z_bg_dy_yoseizo.c.
 * BgDyYoseizo_TrainPlayer. Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d,
 * and MM3D's: the spin-attack animation index compared is 33 (mm's 30), the timer is 30 (mm's 20), the
 * cutscene calls take MM3D's extra argument, the text id is Message_GetCurrentTextId, and the two animation
 * loops are FUN_00512ba4 while the once-through one is FUN_0050f550.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Bg_Dy_Yoseizo/z_bg_dy_yoseizo.h"

#define GREAT_FAIRY_ROTZ(actor) ((actor)->home.rot.z)
#define GREATFAIRY_ANIM_ARMS_FOLDED 6
#define GREATFAIRY_ANIM_CLAPPING 7
#define GREATFAIRY_ANIM_TEACH_SPIN_ATTACK 8

extern "C" {

#ifdef NON_MATCHING
// uses CopyF32 (4 sites). 4 off, the game's length. In the branch that copies the player's position onto
// home.pos, armcc makes the zero for home.rot.z before the x copy and copies x through r1; the game copies
// x through r0 and makes the zero after the z load.
void BgDyYoseizo_TrainPlayer(BgDyYoseizo* self, PlayState* play) {
    s16 csId;
    s32 pad;
    Player* player = GET_PLAYER(play);

    SkelAnime_Update(&self->skelAnime);

    csId = 0;
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_103)) {
        csId = play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_103)]->id;
        Cutscene_ActorTranslateAndYaw(&self->actor, play, Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_103));
    } else {
        if (GREAT_FAIRY_ROTZ(&self->actor) != 0) {
            CopyF32(&self->actor.home.pos.x, &player->actor.world.pos.x);
            CopyF32(&self->actor.home.pos.z, &player->actor.world.pos.z);
            GREAT_FAIRY_ROTZ(&self->actor) = 0;
        } else {
            CopyF32(&player->actor.world.pos.x, &self->actor.home.pos.x);
            CopyF32(&player->actor.world.pos.z, &self->actor.home.pos.z);
        }

        if (self->unk302 & 1) {
            if (self->timer == 0) {
                if (CutsceneManager_IsNext(self->actor.csId, 0)) {
                    CutsceneManager_StartWithPlayerCs(self->actor.csId, &self->actor);
                    self->unk302 &= ~1;
                } else {
                    CutsceneManager_Queue(self->actor.csId, 1);
                }
            }
        } else if (!(self->unk302 & 2) && (player->meleeWeaponState != 0)) {
            if (player->meleeWeaponAnimation >= PLAYER_MWA_SPIN_ATTACK_1H) {
                if (player->unk_B08 >= 0.85f) {
                    self->unk302 |= 1;
                    self->unk302 |= 2;
                    if (Message_GetCurrentTextId() == 0x59A) {
                        Message_CloseTextbox(play);
                    }
                    self->timer = 30;
                    return;
                }
            }

            if (Message_GetCurrentTextId() != 0x59A) {
                Message_StartTextbox(play, 0x59A, &self->actor);
            }
        }
    }

    if (csId != self->unk2F8) {
        switch (csId) {
            case 9:
                FUN_00512ba4(&self->skelAnime, (s32)sBgDyYoseizoAnimations[GREATFAIRY_ANIM_ARMS_FOLDED]);
                break;

            case 10:
                FUN_00512ba4(&self->skelAnime, (s32)sBgDyYoseizoAnimations[GREATFAIRY_ANIM_CLAPPING]);
                break;

            case 11:
                FUN_0050f550(&self->skelAnime, sBgDyYoseizoAnimations[GREATFAIRY_ANIM_TEACH_SPIN_ATTACK]);
                break;

            default:
                break;
        }

        self->unk2F8 = csId;
    }
}
#endif
}
