/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Door/z_en_door.c.
 * `this` is `self`, and FUN_00589d30 is where mm has EnDoor_Idle. EnDoor_OpenScheduleActor, which it sets, and the
 * three ajar actions are mm's.
 * EnDoor_WaitForObject. MM3D's:
 * - the skeleton is set up here (0x2CDE6C), where mm's EnDoor_Init has it: the skeleton and its limb count by dlIndex
 *   (0x2CDE60, 0x2CDE34), the animation by animIndex (0x2CDE50), and two joint tables (0x2CDE48, 0x2CDE20) where mm
 *   passes limbTable for both. mm's sAnimations has pointers, MM3D's numbers.
 * - lockTimer is 15 (0x2CDEE0; mm's 10), and a locked door makes the models at 0x440 (0x2CDF00).
 * FUN_00576c58 (0x576C58) is mm's EnDoor_Open. MM3D's:
 * - the skeleton is updated by FUN_004cfab0 (0x576C88) and the frame tests are FUN_004cfac0 with a step of 2/3
 *   (0x576CB4); the play speed is read with SkelAnime_GetPlaySpeed (0x576D3C).
 * - the sound at unk_204, if there is one, plays 8 frames before the open frame (0x576CAC to 0x576CFC), the sound at
 *   unk_208 where mm has NA_SE_OC_DOOR_OPEN (0x576D28), and the one at D_007881D8.unk_72C, which is then cleared,
 *   where mm has NA_SE_EV_DOOR_CLOSE (0x576DDC to 0x576DEC). */
#include "game/actors/En_Door/z_en_door.h"

extern "C" {

// The skeleton and the limb count for each dlIndex; mm has one skeleton for all.
static const s8 D_006244E4[] = { 16, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 5 };
static const u8 sAnimations[] = { 7, 9, 7, 3, 5, 8, 10, 8, 4, 6 };
static const u8 D_006244FC[] = { 4, 1, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4 };
static const u8 sAnimOpenFrames[] = { 25, 25, 25, 25, 25, 25, 25, 25, 25, 25 };
static const u8 sAnimCloseFrames[] = { 60, 60, 60, 70, 70, 60, 60, 60, 60, 70 };

void EnDoor_WaitForObject(EnDoor* self, PlayState* play) {
    if (!Object_IsLoaded(&play->objectCtx, self->objectSlot)) {
        return;
    }

    self->actor.objectSlot = self->objectSlot;
    FUN_0050f448(&self->actor, play, &self->skelAnime, D_006244E4[self->dlIndex], sAnimations[self->animIndex],
                 self->jointTable, self->morphTable, D_006244FC[self->dlIndex], self->actor.objectSlot, 0);
    self->actionFunc = FUN_00589d30;
    self->actor.world.rot.y = 0;

    if (self->doorType == ENDOOR_TYPE_LOCKED) {
        if (!Flags_GetSwitch(play, self->typeVar.switchFlag)) {
            self->lockTimer = 15;
            FUN_0059debc(&self->unk_440, &self->actor, play, 0);
        }
    } else if ((self->doorType == ENDOOR_TYPE_AJAR) &&
               (Actor_WorldDistXZToActor(&self->actor, &GET_PLAYER(play)->actor) > DOOR_AJAR_SLAM_RANGE)) {
        self->actionFunc = EnDoor_AjarWait;
        self->actor.world.rot.y = -0x1800;
    }
}

void EnDoor_OpenScheduleActor(EnDoor* self, PlayState* play) {
    s32 direction;

    if (self->openTimer != 0) {
        if (self->openTimer >= 0) {
            direction = 1;
        } else {
            direction = -1;
        }
        if (Math_ScaledStepToS(&self->actor.world.rot.y, direction * 0x3E80, 0x7D0)) {
            FUN_00228510(&self->openTimer, 0, 1);
        }
    } else {
        if (Math_ScaledStepToS(&self->actor.world.rot.y, 0, 0x7D0)) {
            self->actionFunc = FUN_00589d30;
            Actor_PlaySfx(&self->actor, NA_SE_EV_AUTO_DOOR_CLOSE);
        }
    }
}

void EnDoor_AjarWait(EnDoor* self, PlayState* play) {
    if (self->actor.xzDistToPlayer < DOOR_AJAR_SLAM_RANGE) {
        self->actionFunc = EnDoor_AjarClose;
    }
}

void EnDoor_AjarOpen(EnDoor* self, PlayState* play) {
    if (self->actor.xzDistToPlayer < DOOR_AJAR_SLAM_RANGE) {
        self->actionFunc = EnDoor_AjarClose;
    } else if (Math_ScaledStepToS(&self->actor.world.rot.y, -0x1800, 0x100)) {
        self->actionFunc = EnDoor_AjarWait;
    }
}

void EnDoor_AjarClose(EnDoor* self, PlayState* play) {
    if (Math_ScaledStepToS(&self->actor.world.rot.y, 0, 0x700)) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_DOOR_CLOSE);
        self->actionFunc = FUN_00589d30;
    }
}

void FUN_00576c58(EnDoor* self, PlayState* play) {
    s32 numEffects;
    s32 i;

    if (DECR(self->lockTimer) == 0) {
        if (FUN_004cfab0(&self->skelAnime)) {
            self->actionFunc = FUN_00589d30;
            self->requestOpen = false;
        } else if ((self->unk_204 != 0) &&
                   FUN_004cfac0(&self->skelAnime, sAnimOpenFrames[self->animIndex] - 8, 2.0f / 3.0f)) {
            Actor_PlaySfx(&self->actor, self->unk_204);
        } else if (FUN_004cfac0(&self->skelAnime, sAnimOpenFrames[self->animIndex], 2.0f / 3.0f)) {
            Actor_PlaySfx(&self->actor, self->unk_208);
            if (SkelAnime_GetPlaySpeed(&self->skelAnime) < 1.5f) {
                numEffects = (s32)(Rand_ZeroOne() * 30.0f) + 50;
                for (i = 0; i < numEffects; i++) {
                    EffectSsBubble_Spawn(play, &self->actor.world.pos, 60.0f, 100.0f, 50.0f, 0.15f);
                }
            }
        } else if (FUN_004cfac0(&self->skelAnime, sAnimCloseFrames[self->animIndex], 2.0f / 3.0f)) {
            Actor_PlaySfx(&self->actor, D_007881D8.unk_72C);
            D_007881D8.unk_72C = 0;
        }
    }
}
}
