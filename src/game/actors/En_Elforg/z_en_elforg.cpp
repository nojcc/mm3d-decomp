/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Elforg/z_en_elforg.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. func_80ACCBB8, EnElforg_CirclePlayer and EnElforg_GetHoldingEnemy
 * are static: MM3D inlines them.
 * EnElforg_ClockTownFairyCollected's freezeTimer is 150 (mm's 100 scaled for 30 frames a second), and
 * CutsceneManager_IsNext and CutsceneManager_Queue take MM3D's extra argument. EnElforg_CirclePlayer first updates
 * the skeleton (mm's does not), so ClockTownFairyCollected reads the player once, before the update; it reads the
 * waist through FUN_0022323c. EnElforg_QuicklyCircleFairyFountain moves on to EnElforg_TurnInFairy at
 * secondaryTimer 45 (mm's 30 scaled for 30 frames a second).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Elforg/z_en_elforg.h"

extern "C" {

static void func_80ACCBB8(EnElforg* self, PlayState* play) {
    play->actorCtx.flags |= ACTORCTX_FLAG_3;
}

static void EnElforg_CirclePlayer(EnElforg* self, PlayState* play) {
    s32 pad;
    Actor* playerActor = &GET_PLAYER(play)->actor;
    Player* player = GET_PLAYER(play);
    f32 orbitRadius;

    SkelAnime_Update(&self->skelAnime);

    if (GET_PLAYER_FORM == PLAYER_FORM_GORON) {
        orbitRadius = 40.0f;
    } else {
        orbitRadius = 20.0f;
    }

    self->actor.world.pos.x = (Math_SinS(self->timer * 0x1000) * orbitRadius) + playerActor->world.pos.x;
    self->actor.world.pos.z = (Math_CosS(self->timer * 0x1000) * orbitRadius) + playerActor->world.pos.z;
    CopyF32(&self->actor.world.pos.y, &FUN_0022323c(player, PLAYER_BODYPART_WAIST)->y);

    EnElforg_SpawnSparkles(self, play, 16);
}

static Actor* EnElforg_GetHoldingEnemy(EnElforg* self, PlayState* play) {
    Actor* enemy;

    for (enemy = GET_FIRST_ENEMY(play); enemy != NULL; enemy = enemy->next) {
        if ((enemy->home.pos.x == self->actor.home.pos.x) && (enemy->home.pos.y == self->actor.home.pos.y) &&
            (enemy->home.pos.z == self->actor.home.pos.z)) {
            return enemy;
        }
    }

    return NULL;
}

void EnElforg_QuicklyCircleFairyFountain(EnElforg* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    EnElforg_MoveToTargetFairyFountain(self, &self->actor.home.pos);

    if (self->secondaryTimer <= 45) {
        self->actionFunc = EnElforg_TurnInFairy;
    }

    self->secondaryTimer--;
}

void EnElforg_SetupTrappedByEnemy(EnElforg* self, PlayState* play) {
    Actor* enemy = EnElforg_GetHoldingEnemy(self, play);

    if ((enemy != NULL) && (enemy->update != NULL)) {
        self->actionFunc = EnElforg_TrappedByEnemy;
        self->enemy = enemy;
    }
}

void EnElforg_HiddenByCollider(EnElforg* self, PlayState* play) {
    if (self->collider.base.acFlags & AC_HIT) {
        EnElforg_InitializeParams(self);
        self->actionFunc = EnElforg_FreeFloating;
        self->actor.draw = EnElforg_Draw;
        self->actor.world.pos.y += 40.0f;
        self->actor.home.pos.y += 40.0f;
        Actor_PlaySfx(&self->actor, NA_SE_EV_CHIBI_FAIRY_SAVED);
    } else {
        CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    }

    func_80ACCBB8(self, play);
}

void EnElforg_ClockTownFairyCollected(EnElforg* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    EnElforg_CirclePlayer(self, play);

    player->actor.freezeTimer = 150;
    player->stateFlags1 |= PLAYER_STATE1_20000000;

    if (Actor_TextboxIsClosing(&self->actor, play)) {
        player->actor.freezeTimer = 0;
        player->stateFlags1 &= ~PLAYER_STATE1_20000000;
        Actor_Kill(&self->actor);
        SET_WEEKEVENTREG(WEEKEVENTREG_08_80);
        CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
        return;
    }

    Actor_PlaySfx_Flagged(&self->actor, NA_SE_PL_CHIBI_FAIRY_HEAL);
    if (CutsceneManager_GetCurrentCsId() != CS_ID_GLOBAL_TALK) {
        if (CutsceneManager_IsNext(CS_ID_GLOBAL_TALK, 0)) {
            CutsceneManager_Start(CS_ID_GLOBAL_TALK, &self->actor);
        } else {
            CutsceneManager_Queue(CS_ID_GLOBAL_TALK, 1);
        }
    }
}
}
