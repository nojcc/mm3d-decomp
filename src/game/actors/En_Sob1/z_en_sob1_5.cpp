/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Sob1/z_en_sob1.c.
 * EnSob1_Walk. `this` is `self`. EnSob1_Walking and EnSob1_GetDistSqAndOrient are static: MM3D inlines them. MM3D's:
 * CutsceneManager_IsNext and CutsceneManager_Queue take a second argument (0x2EAD48, 0x2EAD6C); a footstep plays on
 * frames 15 and 36 of the walk (0x2EAE04 to 0x2EAE48); and the action after the last waypoint is FUN_0036fc14, where mm
 * sets EnSob1_EndWalk (0x2EAE7C).
 * FUN_0036fc14 is mm's EnSob1_EndWalk, with EnSob1_GetDistSqAndOrient and EnSob1_ChangeAnim inlined (static here).
 * MM3D's: the last frame is FUN_00240c08 of the walk by its index, 3 (0x36FC48); it is divided by the play speed as a
 * float, where mm cuts the speed to an s16 (0x36FC5C); the same footsteps as in EnSob1_Walk (0x36FD14 to 0x36FD58); the
 * animation change is FUN_0046bf8c and clears unk_89 (0x36FDD8); and the next action is FUN_0026992c (0x36FDDC).
 * FUN_0036fc14 also reads the skeleton's object at +0x3C through one reference: the game forms its address at the top
 * (0x36FC30). */
#include "game/actors/En_Sob1/z_en_sob1.h"

extern "C" {

static s16 EnSob1_GetDistSqAndOrient(Path* path, s32 pointIndex, Vec3f* pos, f32* distSq) {
    Vec3s* points;
    f32 diffX;
    f32 diffZ;

    if (path != NULL) {
        points = (Vec3s*)Lib_SegmentedToVirtual(path->points);
        points = &points[pointIndex];
        diffX = points->x - pos->x;
        diffZ = points->z - pos->z;
    } else {
        diffX = 0.0f;
        diffZ = 0.0f;
    }
    *distSq = SQ(diffX) + SQ(diffZ);
    return RAD_TO_BINANG(Math_Atan2F_XY(diffZ, diffX));
}

static void EnSob1_Walking(EnSob1* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->cutsceneState == ENSOB1_CUTSCENESTATE_WAITING) {
        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_StartWithPlayerCsAndSetFlag(self->csId, &self->actor);
            self->cutsceneState = ENSOB1_CUTSCENESTATE_PLAYING;
        } else {
            CutsceneManager_Queue(self->csId, 1);
        }
    }
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (self->cutsceneState == ENSOB1_CUTSCENESTATE_STOPPED) {
            if (CutsceneManager_GetCurrentCsId() == CS_ID_GLOBAL_TALK) {
                CutsceneManager_Stop(CS_ID_GLOBAL_TALK);
            }
            self->csId = self->lookFowardCsId;
            CutsceneManager_Queue(self->csId, 1);
            self->cutsceneState = ENSOB1_CUTSCENESTATE_WAITING;
        }
        player->stateFlags2 |= PLAYER_STATE2_20000000;
        self->welcomeTextId = EnSob1_GetWelcome(self, play);
        Message_StartTextbox(play, self->welcomeTextId, &self->actor);
        self->wasTalkedToWhileWalking = true;
    } else {
        if ((player->actor.world.pos.x >= self->posXZRange.xMin &&
             player->actor.world.pos.x <= self->posXZRange.xMax) &&
            (player->actor.world.pos.z >= self->posXZRange.zMin &&
             player->actor.world.pos.z <= self->posXZRange.zMax)) {
            Actor_OfferTalk(&self->actor, play, 400.0f);
        }
    }
}

void EnSob1_Walk(EnSob1* self, PlayState* play) {
    f32 distSq;

    if (self->cutsceneState == ENSOB1_CUTSCENESTATE_WAITING) {
        if (CutsceneManager_IsNext(self->csId, 0)) {
            CutsceneManager_StartWithPlayerCsAndSetFlag(self->csId, &self->actor);
            self->cutsceneState = ENSOB1_CUTSCENESTATE_PLAYING;
        } else {
            CutsceneManager_Queue(self->csId, 1);
        }
    }
    if (self->path != NULL) {
        Math_SmoothStepToS(&self->actor.world.rot.y,
                           EnSob1_GetDistSqAndOrient(self->path, self->waypoint, &self->actor.world.pos, &distSq), 4,
                           0x3E8, 1);
        self->actor.shape.rot.y = self->actor.world.rot.y;
        self->actor.speed = 2.0f;
        if (FUN_0022dc60(&self->skelAnime, 15.0f, 2.0f / 3) || FUN_0022dc60(&self->skelAnime, 36.0f, 2.0f / 3)) {
            Player_PlaySfx((Player*)&self->actor, NA_SE_EV_PIRATE_WALK);
        }
        if (distSq < SQ(5.0f)) {
            self->waypoint++;
            if ((self->path->count - 1) < self->waypoint) {
                self->actor.speed = 0.0f;
                EnSob1_SetupAction(self, FUN_0036fc14);
            }
        }
    }
    Actor_MoveWithGravity(&self->actor);
    EnSob1_Walking(self, play);
}

static void EnSob1_ChangeAnim(SkelAnime* skelAnime, AnimationInfoS* animations, s32 idx) {
    f32 frameCount;

    animations += idx;
    if (animations->endFrame < 0) {
        frameCount = FUN_00240c08(skelAnime, animations->animation);
    } else {
        frameCount = animations->endFrame;
    }
    FUN_0046bf8c(skelAnime, animations->animation, animations->playSpeed, animations->startFrame, frameCount,
                 animations->mode, animations->morphFrames);
    SkelAnime_SetUnk89(skelAnime, 0);
}

void FUN_0036fc14(EnSob1* self, PlayState* play) {
    SkelAnimeUnk3C& anim = self->skelAnime.unk_3C;
    f32 distSq;
    s16 curFrame = anim.curFrame / anim.playSpeed;
    s16 endFrame = FUN_00240c08(&self->skelAnime, (struct AnimationHeader*)3) / anim.playSpeed;

    Math_SmoothStepToS(&self->actor.world.rot.y,
                       EnSob1_GetDistSqAndOrient(self->path, self->waypoint - 1, &self->actor.world.pos, &distSq), 4,
                       0x3E8, 1);
    self->actor.shape.rot.y = self->actor.world.rot.y;
    Math_ApproachF(&self->actor.speed, 0.5f, 0.2f, 1.0f);
    if (FUN_0022dc60(&self->skelAnime, 15.0f, 2.0f / 3) || FUN_0022dc60(&self->skelAnime, 36.0f, 2.0f / 3)) {
        Player_PlaySfx((Player*)&self->actor, NA_SE_EV_PIRATE_WALK);
    }
    if (distSq < 12.0f) {
        self->actor.speed = 0.0f;
        if (endFrame == curFrame) {
            EnSob1_ChangeAnim(&self->skelAnime, D_00683870, BOMB_SHOPKEEPER_ANIM_SIT_AT_COUNTER_START);
            EnSob1_SetupAction(self, FUN_0026992c);
        }
    }
    Actor_MoveWithGravity(&self->actor);
}

#ifdef NON_MATCHING
// It keeps the three items at a scale of 0.2f and draws the cursor's models. 6 words off: the registers of the first
// call's 0 (0x24756C).
void EnSob1_ZoraShopkeeper_Draw(Actor* thisx, PlayState* play) {
    EnSob1* self = (EnSob1*)thisx;
    s32 i;

    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, (void*)FUN_00318768, NULL, &self->actor, 0);
    for (i = 0; i < ARRAY_COUNT(self->items); i++) {
        self->items[i]->actor.scale.x = 0.2f;
        self->items[i]->actor.scale.y = 0.2f;
        self->items[i]->actor.scale.z = 0.2f;
    }
    FUN_003b75b8(play, self->unk_CDC, &self->cursorPos, self->drawCursor, self->unk_C14);
    FUN_004b9bdc(play, self);
}
#endif
}
