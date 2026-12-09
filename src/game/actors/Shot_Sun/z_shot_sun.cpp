/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Shot_Sun/z_shot_sun.c. Function bodies unchanged but for `this`, which is `self` in C++ as in
 * zeldaret/oot3d, and in ShotSun_TriggerFairy MM3D's: CutsceneManager_IsNext, Actor_Spawn and CutsceneManager_Queue
 * take MM3D's extra arguments (0, 1 and 1), ACTOR_DEMO_KANKYO and NA_SE_EV_TRE_BOX_APPEAR are MM3D's ids, and the
 * sound plays at actor.world.pos (mm's at projectedPos). Its timer stays 50 (not scaled to 30 fps).
 * Also ShotSun_SpawnFairy and ShotSun_UpdateHyliaSun, with MM3D's: ShotSun_SpawnFairy leaves fairyType unset
 * (mm's starts it at 0; only the two spawner types set it) and FAIRY_PARAMS masks it with 0xF, and Actor_Spawn takes
 * MM3D's last argument (1) in both.
 * ShotSun_UpdateHyliaSun: spawnPos is local to the magic jar's branch (the game keeps it in the call arguments' stack
 * area), the jar's speed is set before unk152 (mm's after), mm's FAKE `if (1) {}` is dropped, the head's position is
 * FUN_0022323c(player, PLAYER_BODYPART_HEAD) at each use (mm's bodyPartsPos[PLAYER_BODYPART_HEAD]), the cutscene
 * trigger is gCommonData.cutsceneTrigger and the sun's position play->sunPos (mm's envCtx.sunPos); ACTOR_ITEM_ETCETERA
 * is MM3D's id.
 */
#include "game/actors/Shot_Sun/z_shot_sun.h"

extern "C" {

// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1: include/z64save.h's INV_CONTENT;
// src/overlays/actors/ovl_En_Elf/z_en_elf.h's FAIRY_TYPE_7 and FAIRY_PARAMS, with the type's & 0xF that mm's
// comments out; and src/overlays/actors/ovl_Item_Etcetera/z_item_etcetera.h's ITEM_ETC_ARROW_FIRE.
#define INV_CONTENT(item) (gCommonData.save.items[gItemSlots[item]])
#define FAIRY_TYPE_7 7
#define FAIRY_PARAMS(type, boolParam, collectibleFlag) \
    (((type) & 0xF) | (((boolParam) & 0x1) << 8) | ((((collectibleFlag) & 0x7F) << 9) & 0xFE00))
#define ITEM_ETC_ARROW_FIRE 7

void ShotSun_Destroy(Actor* thisx, PlayState* play) {
    ShotSun* self = (ShotSun*)thisx;

    if ((SHOTSUN_GET_TYPE(thisx) != SHOTSUN_FAIRY_SPAWNER_SUNS) &&
        (SHOTSUN_GET_TYPE(thisx) != SHOTSUN_FAIRY_SPAWNER_STORMS)) {
        Collider_DestroyCylinder(play, &self->collider);
    }
}

void ShotSun_UpdateForOcarina(ShotSun* self, PlayState* play) {
    s32 type = SHOTSUN_GET_TYPE(&self->actor);

    if (play->msgCtx.ocarinaMode == OCARINA_MODE_EVENT) {
        switch (play->msgCtx.lastPlayedSong) {
            case OCARINA_SONG_STORMS:
                if (type == SHOTSUN_FAIRY_SPAWNER_STORMS) {
                    self->actionFunc = ShotSun_TriggerFairy;
                    play->msgCtx.ocarinaMode = OCARINA_MODE_END;
                }
                break;

            case OCARINA_SONG_SUNS:
                if (type == SHOTSUN_FAIRY_SPAWNER_SUNS) {
                    self->actionFunc = ShotSun_TriggerFairy;
                    play->msgCtx.ocarinaMode = OCARINA_MODE_END;
                }
                break;
        }
    }
}

void ShotSun_TriggerFairy(ShotSun* self, PlayState* play) {
    if ((self->actor.csId == CS_ID_NONE) || CutsceneManager_IsNext(self->actor.csId, 0)) {
        if (self->actor.csId != CS_ID_NONE) {
            CutsceneManager_Start(self->actor.csId, &self->actor);
        }

        self->actionFunc = ShotSun_SpawnFairy;
        self->timer = 50;

        //! @bug: This Demo_Kankyo spawn will crash because parameter 0x11 is an invalid value (type goes up to 4)
        Actor_Spawn(&play->actorCtx, play, ACTOR_DEMO_KANKYO, self->actor.home.pos.x, self->actor.home.pos.y,
                    self->actor.home.pos.z, 0, 0, 0, 0x11, 1);

        Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_TRE_BOX_APPEAR);
    } else {
        CutsceneManager_Queue(self->actor.csId, 1);
    }
}

void ShotSun_SpawnFairy(ShotSun* self, PlayState* play2) {
    s32 type = SHOTSUN_GET_TYPE(&self->actor);
    s32 fairyType;
    PlayState* play = play2;

    if (self->timer > 0) {
        self->timer--;
    } else {
        CutsceneManager_Stop(self->actor.csId);
        switch (type) {
            case SHOTSUN_FAIRY_SPAWNER_SUNS:
                fairyType = FAIRY_TYPE_7;
                break;

            case SHOTSUN_FAIRY_SPAWNER_STORMS:
                fairyType = FAIRY_TYPE_7;
                break;

            default:
                break;
        }

        Actor_Spawn(&play->actorCtx, play, ACTOR_EN_ELF, self->actor.home.pos.x, self->actor.home.pos.y,
                    self->actor.home.pos.z, 0, 0, 0, FAIRY_PARAMS(fairyType, false, 0), 1);
        Actor_Kill(&self->actor);
    }
}

void ShotSun_UpdateHyliaSun(ShotSun* self, PlayState* play) {
    Vec3s cylinderPos;
    Player* player = GET_PLAYER(play);
    EnItem00* collectible;
    s32 pad;

    if (self->collider.base.acFlags & AC_HIT) {
        Audio_PlaySfx(NA_SE_SY_CORRECT_CHIME);
        if (INV_CONTENT(ITEM_ARROW_FIRE) == ITEM_NONE) {
            Actor_Spawn(&play->actorCtx, play, ACTOR_ITEM_ETCETERA, 700.0f, -800.0f, 7261.0f, 0, 0, 0,
                        ITEM_ETC_ARROW_FIRE, 1);
            gCommonData.cutsceneTrigger = 1;
        } else {
            Vec3f spawnPos;

            spawnPos.x = 700.0f;
            spawnPos.y = -800.0f;
            spawnPos.z = 7261.0f;
            collectible = (EnItem00*)Item_DropCollectible(play, &spawnPos, ITEM00_MAGIC_JAR_BIG);
            if (collectible != NULL) {
                collectible->actor.speed = 0.0f;
                collectible->unk152 = 0x1770;
            }
        }

        Actor_Kill(&self->actor);
        return;
    }

    if ((self->actor.xzDistToPlayer > 120.0f) || (CURRENT_TIME < CLOCK_TIME(6, 30)) ||
        (CURRENT_TIME >= CLOCK_TIME(7, 30))) {
        return;
    }

    cylinderPos.x = FUN_0022323c(player, PLAYER_BODYPART_HEAD)->x + (play->sunPos.x * (1.0f / 6.0f));
    cylinderPos.y = (FUN_0022323c(player, PLAYER_BODYPART_HEAD)->y - 30.0f) + (play->sunPos.y * (1.0f / 6.0f));
    cylinderPos.z = FUN_0022323c(player, PLAYER_BODYPART_HEAD)->z + (play->sunPos.z * (1.0f / 6.0f));

    self->hitboxPos = cylinderPos;

    Collider_SetCylinderPosition(&self->collider, &cylinderPos);
    CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
}
}
