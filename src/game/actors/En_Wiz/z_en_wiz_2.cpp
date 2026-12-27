/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Wiz/z_en_wiz.c: EnWiz_Attack, in a
 * second unit because it calls EnWiz_SetupDisappear out of line, which z_en_wiz.cpp (where EnWiz_Attack would be its
 * only caller) inlines. `this` is `self`. MM3D's: the frame checks are FUN_004cfac0(skel, 6.0f, 2/3) and
 * FUN_0022dc60(skel, animEndFrame, 2/3) for mm's Animation_OnFrame and curFrame >= animEndFrame, curFrame is read
 * where it is compared (mm caches it at the top), the timer is 5 (mm 3), and the ghost test is written > 2 (mm >= 3).
 * EnWiz_StartIntroCutscene (NON_MATCHING) is here too: it inlines EnWiz_SetupAppear, a static copy here, which
 * z_en_wiz.cpp takes the address of; MM3D's CutsceneManager_IsNext and CutsceneManager_Queue take 0 and 1, and
 * EnWiz_SetupAppear's sounds are 0x100050C and 0x100050E. */
#include "game/actors/En_Wiz/z_en_wiz.h"

extern "C" {

void EnWiz_Attack(EnWiz* self, PlayState* play) {
    if (self->fightState > EN_WIZ_FIGHT_STATE_SECOND_PHASE_GHOSTS_COPY_WIZROBE) {
        EnWiz_MoveGhosts(self);
    }

    if (self->timer == 0) {
        if (FUN_004cfac0(&self->skelAnime, 6.0f, 2.0f / 3) && !self->hasActiveProjectile) {
            Player* player = GET_PLAYER(play);
            Vec3f pos;
            s32 type = self->type;

            Math_Vec3f_Copy(&pos, &self->actor.world.pos);
            pos.x += Math_SinS(self->actor.world.rot.y) * 40.0f;
            pos.y += 60.0f;
            pos.z += Math_CosS(self->actor.world.rot.y) * 40.0f;
            if (type == EN_WIZ_TYPE_FIRE_NO_BGM) {
                type = EN_WIZ_TYPE_FIRE;
            }

            Actor_SpawnAsChild(&play->actorCtx, &self->actor, play, ACTOR_EN_WIZ_FIRE, pos.x, pos.y, pos.z,
                               Math_Vec3f_Pitch(&pos, &player->actor.world.pos),
                               Math_Vec3f_Yaw(&pos, &player->actor.world.pos), 0, type * 4);
            self->hasActiveProjectile = true;
            Actor_PlaySfx(&self->actor, NA_SE_EN_WIZ_ATTACK);
            Actor_PlaySfx(&self->actor, NA_SE_PL_MAGIC_FIRE);
        }

        if ((self->skelAnime.unk_3C.curFrame >= 8.0f) && !self->shouldStartTimer) {
            self->timer = 5;
            self->shouldStartTimer = true;
        }

        if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3)) {
            EnWiz_SetupDisappear(self);
        }
    }
}

#ifdef NON_MATCHING
// 5 words off: the game loads the player (through the 0x20DC literal) right after the flags store, before
// EnWiz_SelectPlatform's arguments; armcc loads it with r2 earlier, next to the subCamId offset.
static void EnWiz_SetupAppearInline(EnWiz* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 i;
    s16 angle;

    self->action = EN_WIZ_ACTION_APPEAR;

    if (self->timer == 0) {
        EnWiz_SelectPlatform(self, play);

        if (self->introCutsceneState != EN_WIZ_INTRO_CS_NOT_STARTED) {
            angle = Math_Vec3f_Yaw(&self->actor.world.pos, &player->actor.world.pos);
            self->actor.shape.rot.y = angle;
            self->actor.world.rot.y = angle;
            for (i = 0; i < self->platformCount; i++) {
                self->ghostRot[i].y = Math_Vec3f_Yaw(&self->ghostPos[i], &player->actor.world.pos);
            }

            EnWiz_ChangeAnim(self, EN_WIZ_ANIM_IDLE, true);
            self->shouldStartTimer = false;
            self->targetPlatformLightAlpha = 255;
            Math_Vec3f_Copy(&self->platformLightPos, &self->actor.world.pos);

            if (self->fightState == EN_WIZ_FIGHT_STATE_FIRST_PHASE) {
                Actor_PlaySfx(&self->actor, NA_SE_EN_WIZ_UNARI);
            } else {
                Actor_PlaySfx(&self->actor, NA_SE_EN_WIZ_VOICE);
            }
        }

        self->actionFunc = EnWiz_Appear;
    }
}

void EnWiz_StartIntroCutscene(EnWiz* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCsAndSetFlag(self->actor.csId, &self->actor);
        self->subCamId = CutsceneManager_GetCurrentSubCamId(self->actor.csId);
        self->actor.flags |= ACTOR_FLAG_FREEZE_EXCEPTION;
        EnWiz_SetupAppearInline(self, play);
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}
#endif
}
