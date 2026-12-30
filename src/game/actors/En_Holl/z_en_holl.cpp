/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Holl/z_en_holl.c.
 * EnHoll_RoomTransitionIdle. `this` is `self`. EnHoll_SetupAction is inlined. roomCtx.status is
 * PlayState.roomCtxStatus and bgCoverAlpha is PlayState.bgCoverAlpha.
 * EnHoll_VerticalBgCoverIdle requests the room with Room_RequestNewRoom(play, &roomNum, room, 1). */
#include "game/actors/En_Holl/z_en_holl.h"

extern "C" {

void Room_FinishRoomChange(PlayState* play, void* roomCtx); // 0x227B54
static void EnHoll_SetupAction(EnHoll* self) {
    self->type = EN_HOLL_GET_TYPE(&self->actor);
    self->actionFunc = sEnHollActionFuncs[self->type];
    if ((self->type == EN_HOLL_TYPE_DEFAULT) || (self->type == EN_HOLL_TYPE_SCENE_CHANGER)) {
        self->alpha = 255;
    } else {
        self->actor.draw = NULL;
    }
}

void EnHoll_RoomTransitionIdle(EnHoll* self, PlayState* play) {
    if (play->roomCtxStatus == 0) {
        Room_FinishRoomChange(play, &play->roomNum);
        if (play->bgCoverAlpha == 0) {
            self->bgCoverAlphaActive = false;
        }
        EnHoll_SetupAction(self);
    }
}

#ifdef NON_MATCHING
// 22 off, one word short (73 vs 74). &play->roomNum is one add of the pooled offset 0xC260; the game adds
// 0xC000 and then 0x260. The id shifts match.
void EnHoll_VerticalBgCoverIdle(EnHoll* self, PlayState* play) {
    f32 playerDistFromCentralPlane;

    if ((self->actor.xzDistToPlayer < EN_HOLL_RADIUS) &&
        (playerDistFromCentralPlane = fabsf(self->actor.playerHeightRel),
         playerDistFromCentralPlane < EN_HOLL_ACTIVATION_PLANE_DISTANCE_VERTICAL)) {
        if (playerDistFromCentralPlane < EN_HOLL_LOADING_PLANE_DISTANCE_VERTICAL) {
            play->bgCoverAlpha = 255;
        } else {
            play->bgCoverAlpha = EN_HOLL_SCALE_BG_COVER_ALPHA(playerDistFromCentralPlane);
        }
        if (playerDistFromCentralPlane > EN_HOLL_LOADING_PLANE_DISTANCE_VERTICAL) {
            s32 enHollId = EN_HOLL_GET_ID(&self->actor);
            s32 playerSide = (self->actor.playerHeightRel > 0.0f) ? EN_HOLL_ABOVE : EN_HOLL_BELOW;

            self->actor.room = play->transitionActors.list[enHollId].sides[playerSide].room;

            if ((self->actor.room != play->roomNum) && Room_RequestNewRoom(play, &play->roomNum, self->actor.room, 1)) {
                self->actionFunc = EnHoll_RoomTransitionIdle;
                self->bgCoverAlphaActive = true;
            }
        }
    } else if (self->bgCoverAlphaActive) {
        self->bgCoverAlphaActive = false;
        play->bgCoverAlpha = 0;
    }
}
#endif

#ifdef NON_MATCHING
// 5 words off: the game reads transitionActors.list after it has the index (0x491680), armcc before (entry 1 of
// sEnHollActionFuncs). MM3D's: only in the actor's room (0x49160C).
void EnHoll_VerticalIdle(EnHoll* self, PlayState* play) {
    if (play->roomNum != self->actor.room) {
        return;
    }
    if (self->actor.xzDistToPlayer < EN_HOLL_RADIUS) {
        f32 playerDistFromCentralPlane = fabsf(self->actor.playerHeightRel);

        if (playerDistFromCentralPlane < EN_HOLL_ACTIVATION_PLANE_DISTANCE_VERTICAL) {
            if (playerDistFromCentralPlane > EN_HOLL_LOADING_PLANE_DISTANCE_VERTICAL) {
                s32 enHollId = EN_HOLL_GET_ID(&self->actor);
                s32 playerSide = (self->actor.playerHeightRel > 0.0f) ? EN_HOLL_ABOVE : EN_HOLL_BELOW;

                self->actor.room = play->transitionActors.list[enHollId].sides[playerSide].room;
                if ((self->actor.room != play->roomNum) &&
                    Room_RequestNewRoom(play, &play->roomNum, self->actor.room, 1)) {
                    self->actionFunc = EnHoll_RoomTransitionIdle;
                }
            }
        }
    }
}

// 23 words off: registers, and the address of the room fields is taken before the entry's (0x3C0230). Entry 2 of
// sEnHollActionFuncs. MM3D's: the half width of the Deku Palace (0x3C01C0), and between rooms 1 and 3 of the Stone
// Tower Temple Room_RequestNewRoom gets a 0 (0x3C0264 to 0x3C0298).
void EnHoll_TransparentIdle(EnHoll* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 useViewEye = FUN_001b2650() || (play->csCtx.state != CS_STATE_IDLE);
    Vec3f transformedPlayerPos;
    f32 enHollTop;
    f32 enHollHalfwidth;
    f32 playerDistFromCentralPlane;

    Actor_WorldToActorCoords(&self->actor, &transformedPlayerPos,
                             useViewEye ? &play->view.eye : &player->actor.world.pos);
    if (play->sceneNum == SCENE_PIRATE) {
        enHollHalfwidth = EN_HOLL_HALFWIDTH_TRANSPARENT;
        enHollTop = EN_HOLL_TOP_PIRATE;
    } else if (play->sceneNum == SCENE_22DEKUCITY) { // MM3D's: narrower in the Deku Palace
        enHollHalfwidth = 100.0f;
        enHollTop = EN_HOLL_TOP_DEFAULT;
    } else {
        enHollHalfwidth = EN_HOLL_HALFWIDTH_TRANSPARENT;
        enHollTop = EN_HOLL_TOP_DEFAULT;
    }

    if ((transformedPlayerPos.y > EN_HOLL_BOTTOM_DEFAULT) && (transformedPlayerPos.y < enHollTop) &&
        (fabsf(transformedPlayerPos.x) < enHollHalfwidth)) {
        playerDistFromCentralPlane = fabsf(transformedPlayerPos.z);
        if (playerDistFromCentralPlane < EN_HOLL_ACTIVATION_PLANE_DISTANCE) {
            if (playerDistFromCentralPlane > EN_HOLL_LOADING_PLANE_DISTANCE) {
                s32 arg3 = true;
                s32 enHollId = EN_HOLL_GET_ID(&self->actor);
                s32 playerSide = (transformedPlayerPos.z < 0.0f) ? EN_HOLL_BEHIND : EN_HOLL_BEFORE;
                TransitionActorEntry* transitionActorEntry = &play->transitionActors.list[enHollId];
                s8 room = transitionActorEntry->sides[playerSide].room;

                self->actor.room = room;

                if ((play->sceneNum == SCENE_INISIE_R) || (play->sceneNum == SCENE_INISIE_N)) {
                    if (((play->roomNum == 3) && (room == 1)) || ((play->roomNum == 1) && (room == 3))) {
                        arg3 = false;
                    }
                }
                if ((self->actor.room != play->roomNum) &&
                    Room_RequestNewRoom(play, &play->roomNum, self->actor.room, arg3)) {
                    self->actionFunc = EnHoll_RoomTransitionIdle;
                }
            }
        }
    }
}
#endif
}
